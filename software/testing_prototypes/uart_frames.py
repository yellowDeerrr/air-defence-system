import serial
import struct
import cv2
import numpy as np
from datetime import datetime

PORT = "COM9"       # Change to your port (e.g. /dev/ttyUSB0 on Linux)
BAUD = 921600
# BAUD = 300
# BAUD = 115200

ser = serial.Serial(PORT, BAUD, timeout=5)

print("=" * 60)
print(" UART Video Receiver")
print("=" * 60)
print(f"Listening on {PORT} at {BAUD} baud...")
print("Press Ctrl+C to stop\n")

frame_count = 0

def log(message):
    timestamp = datetime.now().strftime("%H:%M:%S.%f")[:-3]
    print(f"[{timestamp}] {message}")

def read_exact(n):
    """Read exactly n bytes from serial."""
    buf = bytearray()
    while len(buf) < n:
        chunk = ser.read(n - len(buf))
        if not chunk:
            raise TimeoutError(f"Timeout reading {n} bytes")
        buf.extend(chunk)
    return bytes(buf)

def find_sync():
    """Scan until 0xAA 0x55 sync bytes are found."""
    b = ser.read(1)
    while True:
        if b == b'\xAA':
            b2 = ser.read(1)
            if b2 == b'\x55':
                return True
            b = b2
        else:
            b = ser.read(1)

try:
    while True:
        # Find sync
        if not find_sync():
            log("[WARN] Sync timeout")
            continue

        # Read remaining header: frameID (2) + length (4)
        try:
            header = read_exact(6)
        except TimeoutError as e:
            log(f"[WARN] {e}")
            continue

        frame_id = struct.unpack(">H", header[0:2])[0]
        data_len = struct.unpack(">I", header[2:6])[0]

        if data_len == 0 or data_len > 200_000:
            log(f"[WARN] Suspicious data length {data_len}, resyncing...")
            continue

        # Read image data
        try:
            image_data = read_exact(data_len)
        except TimeoutError as e:
            log(f"[ERROR] {e}")
            continue

        # Decode JPEG
        try:
            nparr = np.frombuffer(image_data, dtype=np.uint8)
            img = cv2.imdecode(nparr, cv2.IMREAD_COLOR)

            if img is not None:
                frame_count += 1
                log(f"✓ Frame {frame_id} decoded: {img.shape[1]}x{img.shape[0]} pixels")
                cv2.imshow("UART Stream", img)
                cv2.waitKey(1)
            else:
                log(f"[ERROR] Failed to decode frame {frame_id}")

        except Exception as e:
            log(f"[ERROR] Decoding error: {e}")

except KeyboardInterrupt:
    log("\nStopping receiver...")
    cv2.destroyAllWindows()
    ser.close()
    print(f"\nTotal frames received: {frame_count}")
    print("Done!")