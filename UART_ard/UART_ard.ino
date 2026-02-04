void setup() {
  // Инициализируем последовательный порт на скорости 115200 бод
  Serial.begin(115200);
  // Ждём инициализации порта (актуально для Arduino Leonardo/Micro)
  while (!Serial) { ; }

  Serial.println("Arduino готов к приёму данных...");
}

void loop() {
  // Проверяем, есть ли доступные данные в порту
  if (Serial.available() > 0) {
    // Читаем входящие данные как целое число
    // Функция parseInt() ждёт, пока не получит число или не истечёт таймаут
    int receivedNumber = Serial.parseInt();

    // Проверяем, что мы действительно получили число (а не мусор)
    if (receivedNumber != 0 || Serial.read() == '\n') {
      // Выводим полученное число в монитор порта для отладки
      Serial.print("Получено число: ");
      Serial.println(receivedNumber);

      // Здесь можно использовать полученное число:
      // analogWrite(LED_PIN, receivedNumber);
      // servo.write(receivedNumber);
    }
  }
}