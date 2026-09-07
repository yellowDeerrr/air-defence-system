import serial
import serial.tools.list_ports

SYNC_A   = 0xAA
SYNC_B   = 0x55
END_MARK = 0xBB
MAX_IMG_SIZE = 500_000

def find_esp32_port():
    for p in serial.tools.list_ports.comports():
        if p.vid in (0x303A, 0x10C4):
            return p.device
    return None

port = find_esp32_port()
if not port:
    port = input("ESP32 port not found. Enter manually (e.g. COM4): ").strip()

print(f"Connecting to {port} ...")
ser = serial.Serial(port, timeout=5)
print("Connected.\n")

def read_exact(n: int) -> bytes:
    buf = b""
    while len(buf) < n:
        chunk = ser.read(n - len(buf))
        if not chunk:
            raise TimeoutError(f"Timeout waiting for {n} bytes (got {len(buf)})")
        buf += chunk
    return buf

while True:
    try:
        # --- Scan for sync bytes ---
        b = ser.read(1)
        if not b or b[0] != SYNC_A:
            continue
        b = ser.read(1)
        if not b or b[0] != SYNC_B:
            continue

        # --- Read header: frameID (2) + length (4) + timestamp (4) = 10 bytes ---
        hdr = read_exact(10)
        img_len   = int.from_bytes(hdr[2:6], "big")
        timestamp = hdr[6:10]           # raw 4 bytes — echo these back immediately

        if img_len == 0 or img_len > MAX_IMG_SIZE:
            print(f"[WARN] Suspicious length {img_len} — skipping")
            continue

        # --- Read image payload ---
        read_exact(img_len)

        # --- Read end marker ---
        end = ser.read(1)
        if not end or end[0] != END_MARK:
            print(f"[WARN] Bad end marker {end!r} — discarding")
            continue

        # --- Echo timestamp back as fast as possible ---
        ser.write(timestamp)
        ser.flush()

        # --- Read the result line the ESP32 prints ---
        line = ser.readline().decode(errors="ignore").strip()
        if line:
            print(line)

    except TimeoutError as e:
        print(f"[TIMEOUT] {e}")

    except KeyboardInterrupt:
        print("\nDone.")
        ser.close()
        break