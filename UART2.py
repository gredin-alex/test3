import time, pyb
from machine import LED

led = LED("LED_GREEN")
# Инициализация UART - только один раз!
uart = pyb.UART(3, 115200, timeout=100, timeout_char=100)

def crc8(data, length):
    """CRC8 с начальным значением 0x00 и полиномом 0x07 для совместимости с Arduino"""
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

    # 2. Добавляем смещение и ограничиваем
    data = bytearray(3)
    data[0] = max(0, min(254, num1_scaled + 127))
    data[1] = max(0, min(254, num2_scaled + 127))

    # 3. Создаем массив для CRC (стартовый байт + данные)
    crc_data = bytearray([0xFF, data[0], data[1]])

    # 4. Вычисляем CRC
    data[2] = crc8(crc_data, 3)

    # 5. Отправляем данные
    uart.writechar(0xFF)           # Стартовый байт
    uart.writechar(data[0])        # Данные 1
    uart.writechar(data[1])        # Данные 2
    uart.writechar(data[2])        # CRC

    # Для отладки
    print(f"Sent: {data[0]}, {data[1]}, CRC: {data[2]}")
    return data


while True:
    send_data(30, 50)
    time.sleep_ms(1000)
    led.on()
    time.sleep_ms(500)
    led.off()
    time.sleep_ms(500)
