from PIL import Image

for i in range(1, 13):
    img = Image.open(f'./screens/{i}.jpg')
    img.save(f'./compressed/{i}compressed.jpg', 'JPEG', quality=70)  # Try 60-80

# from PIL import Image
# img = Image.open('screenshot_compressed.jpg').convert('L')  # L = grayscale
# img.save('screenshot_gray.jpg', quality=70)

# import numpy as np
# from PIL import Image

# img = Image.open('screenshot_compressed copy.jpg')
# # Convert to RGB565
# img_array = np.array(img)
# r = (img_array[:,:,0] >> 3) << 11
# g = (img_array[:,:,1] >> 2) << 5
# b = img_array[:,:,2] >> 3
# rgb565 = r | g | b