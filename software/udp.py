import socket
import struct
import cv2
import numpy as np
from datetime import datetime

# UDP socket
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", 8080))
sock.settimeout(5)  # 5 second timeout

print("=" * 60)
print("  UDP Video Receiver")
print("=" * 60)
print("Listening on port 8080...")
print("Press Ctrl+C to stop\n")

# Buffer for reassembling frames
frames = {}  # frame_id -> {'total': int, 'chunks': dict, 'received': int}

frame_count = 0
last_frame_id = -1

def log(message):
    timestamp = datetime.now().strftime("%H:%M:%S.%f")[:-3]
    print(f"[{timestamp}] {message}")

try:
    while True:
        try:
            data, addr = sock.recvfrom(65536)
        except socket.timeout:
            log("No data received for 5 seconds...")
            continue
        
        if len(data) < 4:
            log(f"[WARN] Packet too small: {len(data)} bytes")
            continue
        
        # Parse header: [frameID_high, frameID_low, totalChunks, chunkIdx]
        frame_id = struct.unpack(">H", data[0:2])[0]  # Big-endian 16-bit
        total_chunks = data[2]
        chunk_idx = data[3]
        payload = data[4:]
        
        # log(f"Received: Frame {frame_id}, Chunk {chunk_idx}/{total_chunks-1}, Size {len(payload)} bytes")
        
        # Initialize frame buffer if new
        if frame_id not in frames:
            frames[frame_id] = {
                'total': total_chunks,
                'chunks': {},
                'received': 0
            }
        
        frame = frames[frame_id]
        
        # Store chunk (avoid duplicates)
        if chunk_idx not in frame['chunks']:
            frame['chunks'][chunk_idx] = payload
            frame['received'] += 1
        
        # Check if we have all chunks
        if frame['received'] == frame['total']:
            log(f"Frame {frame_id}: Received all {frame['total']} chunks, reassembling...")
            
            # Reassemble in order
            image_data = bytearray()
            for i in range(frame['total']):
                if i not in frame['chunks']:
                    log(f"[ERROR] Missing chunk {i}!")
                    break
                image_data.extend(frame['chunks'][i])
            else:
                # Decode JPEG
                try:
                    nparr = np.frombuffer(image_data, dtype=np.uint8)
                    img = cv2.imdecode(nparr, cv2.IMREAD_COLOR)
                    
                    if img is not None:
                        frame_count += 1
                        log(f"✓ Frame {frame_id} decoded: {img.shape[1]}x{img.shape[0]} pixels")
                        
                        # Display
                        cv2.imshow("UDP Stream", img)
                        cv2.waitKey(1)
                    else:
                        log(f"[ERROR] Failed to decode frame {frame_id}")
                except Exception as e:
                    log(f"[ERROR] Decoding error: {e}")
            
            # Remove completed frame from buffer
            del frames[frame_id]
            
            # Clean up old incomplete frames (keep only last 5)
            if len(frames) > 5:
                old_frames = sorted(frames.keys())[:-5]
                for old_id in old_frames:
                    log(f"[WARN] Dropping incomplete frame {old_id}")
                    del frames[old_id]
        
except KeyboardInterrupt:
    log("\nStopping receiver...")
    cv2.destroyAllWindows()
    sock.close()
    print(f"\nTotal frames received: {frame_count}")
    print("Done!")