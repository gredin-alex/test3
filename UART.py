
import time, pyb

# Always pass UART 1 for the UART number for your OpenMV Cam.
# The second argument is the UART baud rate.
uart = pyb.UART(3, 115200, timeout = 100, timeout_char = 100)
uart.init(115200, bits=6, parity=False, stop=1, timeout_char=100) #initialize UART

data = bytearray(3)

def crc8(data, len): #function that calculates check sum
    crc = 0xFF
    j = 0
    for i in range(0, len):
        crc = crc ^ data[i];
        for j in range(0, 8):
            if (crc & 0x80):
                crc = (crc << 1) ^ 0x31
            else:
             crc = crc << 1
    return crc




def send_data(num1, num2):
    uart.writechar(255)
    num1 = int((num1) / 3)
    num2 = int((num1) / 3)

    if num1 + 127 > 253:
       data[0] = 253
    elif num1 + 127 < 0:
       data[0] = 0
    else:
       data[0] = num1

    if num2 + 127 > 253:
       data[1] = 253
    elif num2 + 127 < 0:
       data[1] = 0
    else:
       data[1] = num2

    data[2] = crc8(data, 2)

    uart.writechar(int(data[0]))
    uart.writechar(int(data[1]))
    uart.writechar(int(data[2]))

while True:
    send_data(30, 50);
    print(30,50)
    time.sleep_ms(1000)
