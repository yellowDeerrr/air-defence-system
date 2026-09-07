from ultralytics import YOLO
import os

# Load your best model
model = YOLO('models/yolo11n.pt')

# Folder containing new, unlabeled images
source_images = 'continue_training/dataset/train'
# Folder where you will save the generated labels
output_labels = 'continue_training/dataset/labels'
os.makedirs(output_labels, exist_ok=True)

# Run inference with a confidence threshold (e.g., 0.7) to keep only reliable detections
results = model.predict(source=source_images, conf=0.7, save=True, imgsz=640,
                        project=r'F:\Programming\air-defence-system\software\continue_training\res')

for result in results:
    img_path = result.path
    img_filename = os.path.basename(img_path)
    name_without_ext = os.path.splitext(img_filename)[0]

    # Prepare the label file path
    label_file = os.path.join(output_labels, name_without_ext + '.txt')

    # Get boxes: each box is [x_center, y_center, width, height] (normalized) + class, confidence
    boxes = result.boxes
    if boxes is not None:
        with open(label_file, 'w') as f:
            for box in boxes:
                # box.cls is the class id, box.xywhn gives normalized [x_center, y_center, width, height]
                cls = int(box.cls[0])
                xywhn = box.xywhn[0].tolist()  # list of 4 floats
                # Write in YOLO format: class x_center y_center width height
                f.write(f"{cls} {xywhn[0]:.6f} {xywhn[1]:.6f} {xywhn[2]:.6f} {xywhn[3]:.6f}\n")
    else:
        # If no detections, you may choose to create an empty file or skip the image.
        # Creating an empty file tells YOLO that this image has no objects.
        open(label_file, 'w').close()