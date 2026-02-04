#define MESSAGE_LEN 4  // Пример: [0xFF, data1, data2, CRC]

uint8_t crc8(uint8_t *data, uint8_t len) {
  uint8_t crc = 0x00;
  for(uint8_t i = 0; i < len; i++) {
    crc ^= data[i];
    for(uint8_t j = 0; j < 8; j++) {
      if(crc & 0x80) {
        crc = (crc << 1) ^ 0x07;
      } else {
        crc <<= 1;
      }
    }
  }
  return crc;
}

int8_t communication() {
  uint8_t data[MESSAGE_LEN];
  
  if(Serial.available() < MESSAGE_LEN) {
    return -1;
  }
  
  // Читаем и проверяем стартовый байт
  if(Serial.read() != 0xFF) {
    return -2;
  }
  
  data[0] = 0xFF;
  for(int i = 1; i < MESSAGE_LEN; i++) {
    data[i] = Serial.read();
  }
  
  uint8_t check = crc8(data, MESSAGE_LEN - 1);
  
  if(check == data[MESSAGE_LEN - 1]) {
    // Вывод данных
    for(int i = 1; i < MESSAGE_LEN - 1; i++) {
      Serial.print("Byte ");
      Serial.print(i);
      Serial.print(": ");
      Serial.println(data[i]-127);
    }
    return 0;
  }
  return -4;
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  int8_t result = communication();
  if(result < 0) {
    // Обработка ошибок
    delay(10);
  }
}