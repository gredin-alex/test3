# This work is licensed under the MIT license.
# Copyright (c) 2013-2023 OpenMV LLC. All rights reserved.
# https://github.com/openmv/openmv/blob/master/LICENSE
#
# Color Binary Filter Example
#
# This script shows off the binary image filter. You may pass binary any
# number of thresholds to segment the image by.

import sensor
import time

sensor.reset()
sensor.set_framesize(sensor.QVGA) #размер 320x240 пикселей
sensor.set_pixformat(sensor.RGB565) #формат RGB565
sensor.skip_frames(time=2000)
clock = time.clock()

# Use the Tools -> Machine Vision -> Threshold Edtor to pick better thresholds.
red_threshold = ((31, 59, 30, 87, 14, 59))  # L A B
green_threshold = (0, 100, -128, 0, 0, 127)  # L A B
blue_threshold = (0, 100, -128, 127, -128, 0)  # L A B

while True:

    clock.tick()
    img = sensor.snapshot()
    img.binary([red_threshold])
    #blobs = img.find_blobs([red_threshold])
    #blobs = img.find_blobs([red_threshold], roi=(50, 30, 100, 80))

    clock.tick()
    img = sensor.snapshot()
    for blob in img.find_blobs(
        [red_threshold], pixels_threshold=100, area_threshold=100, merge=True, margin=10
    ):
        img.draw_rectangle(blob.rect())
        img.draw_cross(blob.cx(), blob.cy())
        if(blob.cx()>img.width()//2):
            print("right")
        else:
            print("left")
#image.height() #высота изображения
#image.width() #ширина изображения

#for blob in img.find_blobs(
#    [red_threshold], pixels_threshold=100, area_threshold=100, merge=True, margin=10
#):         поиск всех пикселей по red_threshold
#blob.cx() координата по X
#blob.cy() координата по Y

