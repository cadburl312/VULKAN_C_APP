from PIL import Image

# Load image
img = Image.open("2k_neptune.jpg")

# Resize to 8192 x 4096
resized = img.resize((8192, 4096), Image.LANCZOS)

# Save result
resized.save("8k_neptune.jpg")