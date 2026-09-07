import cv2
from ultralytics import YOLO
import time
import serial

model = YOLO("models/combined_corrected_yolo11n.pt")
ser = serial.Serial('COM8', 115200)

DEADZONE      = 0.02   # normalized units (2% of frame width)
SEND_INTERVAL = 0.02  

last_sent_error = 0.0
last_send_time  = 0.0

cam = cv2.VideoCapture(2)
prev_time = time.time()  # <-- add this

while cam.isOpened():
    ret, frame = cam.read()
    if not ret:
        break

    # FPS counter
    now = time.time()
    fps = 1.0 / (now - prev_time)
    prev_time = now
    cv2.putText(frame, f"FPS: {fps:.1f}", (10, 30),
                cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
    print(f"{fps:.1f} fps")

    frame_width = frame.shape[1]
    half_width  = frame_width / 2.0

    results = model.predict(source=frame, verbose=False, device=0, classes=[0], conf=0.55)
    boxes   = results[0].boxes

    if boxes is not None and len(boxes) > 0:
        best_box = boxes[boxes.conf.argmax()]
        x1, _, x2, _ = best_box.xyxy[0].tolist()
        center_x = (x1 + x2) / 2.0

        # normalized error: -1.0 = full left, +1.0 = full right, 0 = centered
        error = (center_x - half_width) / half_width

        now = time.time()
        delta = abs(error - last_sent_error)

        if delta > DEADZONE and (now - last_send_time) >= SEND_INTERVAL:
            ser.write(f"{error:.4f}\n".encode())
            print(f"error: {error:+.3f}")
            last_sent_error = error
            last_send_time  = now

    cv2.imshow("YOLO", results[0].plot())
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cam.release()
ser.close()
cv2.destroyAllWindows()