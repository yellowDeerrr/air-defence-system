import cv2
import numpy as np

# Create test image
img = np.random.randint(0, 255, (180, 320, 3), dtype=np.uint8)

# Add some features for YOLO to detect
cv2.rectangle(img, (100, 70), (160, 134), (255, 0, 0), -1)  # Blue rectangle (fake drone)
cv2.putText(img, "Test", (120, 110), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

# Encode with LOW quality
encode_param = [int(cv2.IMWRITE_JPEG_QUALITY), 20]  # 20% quality
_, buffer = cv2.imencode('.jpg', img, encode_param)

print(f"Original size would be: 172800 bytes")
print(f"Compressed size: {len(buffer)} bytes ({len(buffer)/172800*100:.1f}%)")
print(f"Reduction: {172800 - len(buffer)} bytes saved")

# Generate C header file
output_path = '../air-defence/include/debug_image.h'

with open(output_path, 'w') as f:
    f.write('#pragma once\n')
    f.write('#include <Arduino.h>\n\n')
    f.write(f'static const unsigned int debug_image_len = {len(buffer)};\n')
    f.write('static const byte debug_image[] = {\n  ')
    
    for i, byte in enumerate(buffer):
        f.write(f'0x{byte:02x}')
        if i < len(buffer) - 1:
            f.write(', ')
        if (i + 1) % 12 == 0 and i < len(buffer) - 1:
            f.write('\n  ')
    
    f.write('\n};\n')

print(f"\n✓ Created: {output_path}")
print("\nNow:")
print("1. Rebuild and upload ESP32 code")
print("2. You should see ~10-20ms send times instead of 1000ms+")