# from ultralytics import YOLO

# if __name__ == '__main__':
#     # Load pretrained model
#     print("Loading YOLOv10n model...")
#     model = YOLO('weights/yolo11m.pt')
    
#     # Train on your CS2 dataset
#     print("Starting training on GPU...")
#     results = model.train(
#         data='datasets/data.yaml',
#         epochs=100,
#         imgsz=640,
#         batch=16,
#         device=0,
#         project='runs/train',
#         name='drone_model_yolo11m',
        # patience=50,
        # save=True,
        # plots=True
#     )
    
#     print("Training complete!")
#     print(f"Best model saved to: runs/train/drone_modelyolo11m/weights/best.pt")


from ultralytics import YOLO

# Load a COCO-pretrained YOLO11n model

model_version = "yolo11n"

if __name__ == "__main__":
    model = YOLO(f"weights/{model_version}.pt")

    # Train the model on the COCO8 example dataset for 100 epochs
    results = model.train(
    data="datasets/first_and_second_corrected/data.yaml", 
    epochs=100, 
    imgsz=640, 
    workers=3, 
    batch=26, 
    device=0,
    project=r'F:\Programming\air-defence-system\software\runs\train',  # Absolute path
    name=f'drone_model_combined_datasets_corrected_mistakes_{model_version}'
)

# Run inference with the YOLO11n model on the 'bus.jpg' image
# results = model("path/to/bus.jpg")