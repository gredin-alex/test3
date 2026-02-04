import pyb
import sensor
import time
import math
from machine import LED


led = LED("LED_GREEN")

white = (0, 0, 0)
redAngle = 0
redDistance = 0
old_area = 60

#настройка камеры
sensor.reset()
sensor.set_framesize(sensor.QVGA) #размер 320x240 пикселей
sensor.set_pixformat(sensor.RGB565) #формат RGB565
sensor.set_auto_gain(True)
# отключаем автоэкспозицию для стабильности
sensor.set_auto_exposure(False)
sensor.set_auto_whitebal(True)
print(sensor.get_rgb_gain_db())
sensor.set_auto_whitebal(False, rgb_gain_db = white)

sensor.skip_frames(time=1000)
clock = time.clock()


image_height = sensor.height()
image_width = sensor.width()

#маска для красных объектов
green_threshold = ((0, 100, -128, 127, -121, -1))  # L A B

# Инициализация UART
uart = pyb.UART(3, 115200, timeout=100, timeout_char=100)



def crc8(data, length):
    #CRC8 с начальным значением 0x00 и полиномом 0x07 для совместимости с Arduino
    crc = 0x00
    for i in range(length):
        crc ^= data[i]
        for j in range(8):
            if crc & 0x80:
                crc = ((crc << 1) ^ 0x07) & 0xFF
            else:
                crc = (crc << 1) & 0xFF
    return crc

def send_data(num1, num2):
    # 1. Масштабируем значения (-127..127 -> 0..254)
    num1_scaled = int(num1)
    num2_scaled = int(num2)

    data = bytearray(3)
    data[0] = max(0, min(254, num1_scaled + 127))
    data[1] = max(0, min(254, num2_scaled + 127))

    # 2. Создаем массив для CRC (стартовый байт + данные)
    crc_data = bytearray([0xFF, data[0], data[1]])

    # 3. Вычисляем CRC
    data[2] = crc8(crc_data, 3)

    # 4. Отправляем данные
    uart.writechar(0xFF)           # Стартовый байт
    uart.writechar(data[0])        # Данные 1
    uart.writechar(data[1])        # Данные 2
    uart.writechar(data[2])        # CRC

    # Для отладки
    print(f"Sent: {data[0]}, {data[1]}, CRC: {data[2]}")
    return data


def get_distance(x, y):
    distance = math.sqrt(x * x + y * y) #теорема Пифагора
    return distance


while True:
    try:
        clock.tick()
        img = sensor.snapshot()#.mask_circle(160, 120, 120)
        #img.binary([green_threshold])
        #blobs = img.find_blobs([green_threshold])
        #blobs = img.find_blobs([green_threshold], roi=(50, 30, 100, 80))

        clock.tick()
        old_area = 60
        for blob in img.find_blobs(
            [green_threshold], pixels_threshold=100, area_threshold=100, merge=True, margin=10):
            img.draw_rectangle(blob.rect())
            img.draw_cross(blob.cx(), blob.cy())
            if(blob[2] * blob[3] > old_area):
                old_area = blob[2] * blob[3]
            #if(blob.cx()>img.width()//2):
            #    print("right")
            #else:
            #    print("left")
        #redAngle = math.floor(math.atan2(blob.cx(), blob.cy()) * 57.3) #считаем угол
        redAngle = (blob.cx() - image_width // 2 )* 0.21 #0.21-коэффициент для превращения в градусы
        send_data(int(-redAngle), redDistance)
        print(redAngle, "   ", redDistance, "  ", image_width)
    except:
        pass

#image.height() #высота изображения
#image.width() #ширина изображения

#for blob in img.find_blobs(
#    [green_threshold], pixels_threshold=100, area_threshold=100, merge=True, margin=10
#):         поиск всех пикселей по green_threshold
#blob.cx() координата по X
#blob.cy() координата по Y
