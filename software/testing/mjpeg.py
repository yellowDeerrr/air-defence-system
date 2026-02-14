import cv2

cap = cv2.VideoCapture("http://192.168.137.39/stream")

while True:
    ret, frame = cap.read()
    if not ret:
        break
    cv2.imshow("ESP32", frame)
    if cv2.waitKey(1) == 27:
        break
