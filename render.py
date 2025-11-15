import cv2
import sys
import numpy as np

# Store command line arguments in variables
filename = sys.argv[1]
manip = sys.argv[2]

# Open the image file
img = cv2.imread(filename)
# Get the dimensions (in pixels) of the image
dimensions = img.shape
# Copy the original image into an image for manipulation
img_manip = cv2.resize(img, (dimensions[1], dimensions[0]))
white = [255, 255, 255]
for x in range(dimensions[0]):
    for y in range(dimensions[1]):
        if manip == 'flip':
            img_manip[x, y] = img[dimensions[0]-1-x, y]
        elif manip == 'mirror':
            img_manip[x, y] = img[x, dimensions[1] - 1 - y]
        elif manip == 'invert':
            #could have done white[0] for all whites, but figured it would help readability
            img_manip[x, y] = [white[0] - img[x, y][0],
                               white[1] - img[x, y][1],
                               white[2] - img[x, y][2]]
# Displays the original image in the top left corner of the screen.
image = 'Original image'
cv2.namedWindow(image)
cv2.moveWindow(image, 0, 0)
cv2.imshow(image, img)
#display the manipulated image
manip_title = f"manip-{manip}"
cv2.namedWindow(manip_title)
cv2.moveWindow(manip_title, dimensions[1] + 50, 0)
cv2.imshow(manip_title, img_manip)

#manipulate images to get each 1/4 of the kaleidoscope
flipped = cv2.flip(img_manip, 0)
mirrored = cv2.flip(img_manip, 1)
#combine images
top = np.concatenate((img_manip, mirrored), axis=1)
bottom = np.concatenate((flipped, cv2.flip(flipped, 1)), axis=1)
#combine to make kaleidoscope
kaleidoscope = np.concatenate((top, bottom), axis=0)
#save image
cv2.imwrite('kaleidoscope.jpg', kaleidoscope)
#display
cv2.imshow('Kaleidoscope', kaleidoscope)

# Infinite loop to keep the windows open until the escape key is pressed.
while True:
    k = cv2.waitKey(1)
    if k == 27:
        cv2.destroyAllWindows()
        exit()

