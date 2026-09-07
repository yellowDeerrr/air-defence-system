import cv2
from ultralytics import YOLO
import time
import serial

# model = YOLO("weights/yolo11n.pt")
model = YOLO("models/combined_corrected_yolo11n.pt")


cam = cv2.VideoCapture(1)
while cam.isOpened():
    ret, frame = cam.read()
    if not ret:
        break

    cv2.imshow("YOLO", frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cam.release()
cv2.destroyAllWindows()
# import cv2
# from ultralytics import YOLO
# import time
# import serial

# # model = YOLO("weights/yolo11n.pt")
# model = YOLO("models/combined_corrected_yolo11n.pt")

# # Adjust port and baudrate to match your ESP32
# # ser = serial.Serial('COM9', 115200)  # Linux: '/dev/ttyUSB0'
# ser = serial.Serial('COM5', 115200)  # Linux: '/dev/ttyUSB0'
# time.sleep(2)  # Wait for serial connection to settle

# cam = cv2.VideoCapture(1)
# while cam.isOpened():
#     ret, frame = cam.read()
#     if not ret:
#         break

#     frame_width = frame.shape[1]

#     results = model.predict(
#         source=frame,
#         verbose=True,
#         device=0,
#         classes=[0]
#     )

#     boxes = results[0].boxes
#     if boxes is not None and len(boxes) > 0:
#         # Pick the most confident detection
#         best_box = boxes[boxes.conf.argmax()]

#         # Get bounding box center X
#         x1, y1, x2, y2 = best_box.xyxy[0].tolist()
#         center_x = (x1 + x2) / 2

#         # Normalize to 0.0 → 1.0
#         position = center_x / frame_width
#         position = round(max(0.0, min(1.0, position)), 3)

#         print(f"Object position: {position}")

#         # Send to ESP32 via serial
#         ser.write(f"{position}\n".encode())

#     result_frame = results[0].plot()
#     cv2.imshow("YOLO", result_frame)

#     if cv2.waitKey(1) & 0xFF == ord('q'):
#         break

# cam.release()
# ser.close()
# cv2.destroyAllWindows()