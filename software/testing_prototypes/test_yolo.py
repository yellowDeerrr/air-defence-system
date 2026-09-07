from ultralytics import YOLO
import time

# Load a pretrained YOLOv10n model
model = YOLO("models/combined_corrected_yolo11n.pt")
# model_a = YOLO("models/combined_yolo11n.pt")

# Perform object detection on an image
# results = model("test.png")
# results_a = model_a("test.png")
# results = model("test_images/PXL_20260213_135957440.jpg")
# model.predict("test_images", save=True, project=r'F:\Programming\air-defence-system\software\runs\predict\first_manual')
model.predict("test_images", save=True, project=r'F:\Programming\air-defence-system\software\runs\predict\combined_corrected')
# model_a.predict("test_images", save=True, project=r'F:\Programming\air-defence-system\software\runs\predict\combined')

# Display the results
# results[0].show()
# time.sleep(1)
# results[0].show()
