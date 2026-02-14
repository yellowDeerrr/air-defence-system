import asyncio
import websockets
import numpy as np
import cv2

ESP_IP = "192.168.137.39"
PORT = 82

buffer = b''

async def receive():
    global buffer

    uri = f"ws://{ESP_IP}:{PORT}"
    async with websockets.connect(uri, max_size=None) as websocket:
        print("Connected")

        while True:
            data = await websocket.recv()
            buffer += data

            # JPEG закінчується на FF D9
            if buffer[-2:] == b'\xff\xd9':
                img_array = np.frombuffer(buffer, dtype=np.uint8)
                frame = cv2.imdecode(img_array, cv2.IMREAD_COLOR)

                if frame is not None:
                    cv2.imshow("ESP32 Stream", frame)

                buffer = b''

                if cv2.waitKey(1) & 0xFF == 27:
                    break

asyncio.run(receive())
