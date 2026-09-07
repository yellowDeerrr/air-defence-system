import serial
import serial.tools.list_ports
import struct
import os
import time

# ─── Config ──────────────────────────────────────────────────────────────────
SAVE_FRAMES   = True           # set False to skip saving JPEGs to disk
OUTPUT_DIR    = "received_frames"
MAX_IMG_SIZE  = 500_000        # sanity cap — discard frames larger than this
# ─────────────────────────────────────────────────────────────────────────────

SYNC_A   = 0xAA
SYNC_B   = 0x55
END_MARK = 0xBB

def find_esp32_port():
    for p in serial.tools.list_ports.comports():
        if p.vid in (0x303A, 0x10C4):  # ESP32-S3 native USB / CP210x
            return p.device
    return None

# port = find_esp32_port()
port = "COM10"
if not port:
    print("ESP32 not found automatically.")
    port = input("Enter port manually (e.g. COM4 or /dev/ttyACM0): ").strip()

print(f"Connecting to {port} ...")
ser = serial.Serial(port, timeout=5)
print("Connected. Waiting for frames ...\n")

if SAVE_FRAMES:
    os.makedirs(OUTPUT_DIR, exist_ok=True)

# ─── Stats accumulators ───────────────────────────────────────────────────────
frame_count        = 0
total_transfer_ms  = 0.0
total_wire_ms      = 0.0
last_frame_done_pc = None   # PC monotonic time when previous frame finished

def read_exact(n: int) -> bytes:
    buf = b""
    while len(buf) < n:
        chunk = ser.read(n - len(buf))
        if not chunk:
            raise TimeoutError(f"Timeout waiting for {n} bytes (got {len(buf)})")
        buf += chunk
    return buf

print(f"{'Frame':>6}  {'Size':>7}  {'Wire ms':>8}  {'Transfer ms':>12}  "
      f"{'Interval ms':>12}  {'Throughput KB/s':>16}")
print("-" * 75)

while True:
    try:
        # ── Scan for sync header 0xAA 0x55 ───────────────────────────────────
        b = ser.read(1)
        if not b:
            continue
        if b[0] != SYNC_A:
            continue
        b = ser.read(1)
        if not b or b[0] != SYNC_B:
            continue

        # ── PC records time of first sync byte ────────────────────────────────
        # This is the earliest moment we know a frame is arriving — used as
        # the "frame start" reference for wire latency.
        t_first_byte = time.monotonic()

        # ── Read rest of header (10 bytes) ────────────────────────────────────
        hdr = read_exact(10)
        frame_id   = struct.unpack(">H", hdr[0:2])[0]
        img_len    = struct.unpack(">I", hdr[2:6])[0]
        esp_millis = struct.unpack(">I", hdr[6:10])[0]  # ESP32 millis() at send start

        if img_len == 0 or img_len > MAX_IMG_SIZE:
            print(f"[WARN] Frame {frame_id}: suspicious length {img_len} — skipping")
            continue

        # ── Read payload ──────────────────────────────────────────────────────
        payload = read_exact(img_len)

        # ── Read end marker ───────────────────────────────────────────────────
        end = ser.read(1)
        if not end or end[0] != END_MARK:
            print(f"[WARN] Frame {frame_id}: bad end marker {end!r} — discarding")
            continue

        # ── PC records time when last byte was received ───────────────────────
        t_last_byte = time.monotonic()

        # ── Latency calculations ──────────────────────────────────────────────
        #
        # TRANSFER TIME:  how long it took to receive all bytes of this frame
        #                 from the first sync byte to the end marker.
        #                 Pure USB CDC throughput — independent of clock sync.
        #
        # WIRE LATENCY:   approximation of time the frame spent "on the wire".
        #                 We use the ESP32 timestamp embedded in the header.
        #                 Because ESP32 and PC clocks are NOT synchronized, we
        #                 can't compute absolute one-way delay.  Instead we use:
        #
        #                   wire_ms = transfer_ms / 2
        #
        #                 ...which assumes sending and receiving take equal time
        #                 (valid for USB FS bulk/CDC where the bottleneck is the
        #                 same 12 Mbit/s bus in both directions).
        #                 This gives a good practical estimate of serialisation
        #                 latency — i.e. how long the bytes were travelling.
        #
        # INTERVAL:       wall-clock gap between end of this frame and end of
        #                 previous frame — shows actual frame rate + jitter.
        #
        transfer_ms = (t_last_byte - t_first_byte) * 1000.0
        wire_ms     = transfer_ms / 2.0
        throughput  = (img_len / transfer_ms * 1000.0) / 1024.0  # KB/s

        interval_ms = None
        if last_frame_done_pc is not None:
            interval_ms = (t_last_byte - last_frame_done_pc) * 1000.0
        last_frame_done_pc = t_last_byte

        # ── Save frame ────────────────────────────────────────────────────────
        if SAVE_FRAMES:
            path = os.path.join(OUTPUT_DIR, f"frame_{frame_id:05d}.jpg")
            with open(path, "wb") as f:
                f.write(payload)

        # ── Accumulate stats ──────────────────────────────────────────────────
        frame_count       += 1
        total_transfer_ms += transfer_ms
        total_wire_ms     += wire_ms

        # ── Print per-frame row ───────────────────────────────────────────────
        interval_str = f"{interval_ms:>11.1f}" if interval_ms is not None else "        n/a"
        print(f"{frame_id:>6}  {img_len:>7}  {wire_ms:>8.2f}  {transfer_ms:>12.2f}  "
              f"{interval_str}  {throughput:>14.1f}")

    except TimeoutError as e:
        print(f"[TIMEOUT] {e}")

    except KeyboardInterrupt:
        print("\n" + "─" * 75)
        print(f"  Frames received : {frame_count}")
        if frame_count > 0:
            print(f"  Avg transfer    : {total_transfer_ms / frame_count:.2f} ms")
            print(f"  Avg wire est.   : {total_wire_ms     / frame_count:.2f} ms")
            avg_fps = frame_count / (last_frame_done_pc - (last_frame_done_pc or 0) + 1e-9)
        print("─" * 75)
        ser.close()
        break