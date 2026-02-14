import asyncio
import websockets
import numpy as np
import cv2
import json
from ultralytics import YOLO
from datetime import datetime
import socket

# Configuration
WS_HOST = "0.0.0.0"
WS_PORT = 8080
MAX_MESSAGE_SIZE = 10 * 1024 * 1024
MODEL_PATH = "./models/best.pt"

model = None
frame_count = 0
detection_count = 0


def log(message):
    timestamp = datetime.now().strftime("%H:%M:%S.%f")[:-3]
    print(f"[{timestamp}] {message}")


def get_local_ip():
    """Get the local IP address"""
    try:
        # Create a socket to determine local IP
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("8.8.8.8", 80))
        local_ip = s.getsockname()[0]
        s.close()
        return local_ip
    except:
        return "Unknown"


async def handle_client(websocket):
    global frame_count, detection_count
    
    client_ip = websocket.remote_address[0]
    log(f"✓ ESP32 CONNECTED from {client_ip}")
    
    try:
        async for message in websocket:
            frame_count += 1
            
            if not isinstance(message, bytes):
                log(f"[WARN] Received non-binary message, skipping")
                continue
            
            log(f"Frame #{frame_count}: Received {len(message)} bytes")
            
            try:
                nparr = np.frombuffer(message, dtype=np.uint8)
                frame = cv2.imdecode(nparr, cv2.IMREAD_COLOR)
                
                if frame is None:
                    log(f"[ERROR] Failed to decode JPEG image")
                    continue
                    
                log(f"  ✓ Decoded frame: {frame.shape[1]}x{frame.shape[0]} pixels")
                
            except Exception as e:
                log(f"[ERROR] Image decoding failed: {e}")
                continue
            
            try:
                results = model(frame, verbose=False)
                
                cx, cy = None, None
                confidence = None
                
                for result in results:
                    boxes = result.boxes
                    if boxes is not None and len(boxes) > 0:
                        box = boxes[0]
                        x1, y1, x2, y2 = box.xyxy[0].cpu().numpy()
                        
                        cx = int((x1 + x2) / 2)
                        cy = int((y1 + y2) / 2)
                        confidence = float(box.conf[0])
                        
                        detection_count += 1
                        log(f"  ✓ DRONE DETECTED: center=({cx}, {cy}), confidence={confidence:.2f}")
                        break
                
                if cx is None:
                    log(f"  - No drone detected")
                
            except Exception as e:
                log(f"[ERROR] YOLO inference failed: {e}")
                continue
            
            try:
                if cx is not None and cy is not None:
                    response_data = {
                        "cx": cx,
                        "cy": cy,
                        "confidence": round(confidence, 3),
                        "frame": frame_count
                    }
                else:
                    response_data = {
                        "cx": None,
                        "cy": None,
                        "confidence": 0.0,
                        "frame": frame_count
                    }
                
                response_json = json.dumps(response_data)
                await websocket.send(response_json)
                log(f"  → Sent: {response_json}")
                
            except Exception as e:
                log(f"[ERROR] Failed to send response: {e}")
    
    except websockets.exceptions.ConnectionClosedOK:
        log(f"ESP32 disconnected normally from {client_ip}")
    
    except websockets.exceptions.ConnectionClosedError as e:
        log(f"[ERROR] ESP32 connection error from {client_ip}: {e}")
    
    except Exception as e:
        log(f"[ERROR] Unexpected error: {e}")
        import traceback
        traceback.print_exc()
    
    finally:
        log(f"✗ Connection closed with {client_ip}")
        log(f"Stats: {frame_count} frames, {detection_count} detections")


async def main():
    global model
    
    print("=" * 60)
    print("  Air Defence - Python WebSocket Server")
    print("=" * 60)
    print()
    
    # Show network info
    local_ip = get_local_ip()
    log(f"Local IP: {local_ip}")
    log(f"Server will listen on: {WS_HOST}:{WS_PORT}")
    log(f"ESP32 should connect to: ws://{local_ip}:{WS_PORT}/")
    print()
    
    # Load YOLO model
    log("Loading YOLO model...")
    try:
        model = YOLO(MODEL_PATH)
        log(f"✓ Model loaded: {MODEL_PATH}")
    except Exception as e:
        log(f"✗ ERROR: Failed to load model: {e}")
        return
    
    print()
    log(f"Starting WebSocket server on port {WS_PORT}...")
    print()
    log("=" * 60)
    log("  WAITING FOR ESP32 CONNECTION...")
    log("  Press Ctrl+C to stop")
    log("=" * 60)
    print()
    
    try:
        server = await websockets.serve(
            handle_client,
            WS_HOST,
            WS_PORT,
            max_size=MAX_MESSAGE_SIZE,
            ping_interval=20,
            ping_timeout=10
        )
        
        log("✓ Server started successfully!")
        log(f"Listening on {WS_HOST}:{WS_PORT}")
        print()
        
        await asyncio.Future()
            
    except OSError as e:
        log(f"✗ ERROR: Cannot start server - {e}")
        log(f"Port {WS_PORT} might be in use. Try:")
        log(f"  netstat -ano | findstr :{WS_PORT}")
        log(f"Then kill the process with: taskkill /PID <PID> /F")
    
    except KeyboardInterrupt:
        log("Server stopped by user (Ctrl+C)")
    
    except Exception as e:
        log(f"✗ ERROR: {e}")
        import traceback
        traceback.print_exc()


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\n✓ Shutdown complete")