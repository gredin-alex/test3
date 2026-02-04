// Определение пинов для моторов
#define motor1Pin1 2 // Мотор 1, пин 1
#define motor1Pin2 3 // Мотор 1, пин 2
#define motor2Pin1 4 // Мотор 2, пин 1
#define motor2Pin2 5 // Мотор 2, пин 2
#define motor3Pin1 6 // Мотор 3, пин 1
#define motor3Pin2 7 // Мотор 3, пин 2
#define motor4Pin1 8 // Мотор 4, пин 1
#define motor4Pin2 9 // Мотор 4, пины 2

void setup() {
    // Настройка пинов как выходные
    pinMode(motor1Pin1, OUTPUT);
    pinMode(motor1Pin2, OUTPUT);
    pinMode(motor2Pin1, OUTPUT);
    pinMode(motor2Pin2, OUTPUT);
    pinMode(motor3Pin1, OUTPUT);
    pinMode(motor3Pin2, OUTPUT);
    pinMode(motor4Pin1, OUTPUT);
    pinMode(motor4Pin2, OUTPUT);
}

void loop() {
    // Пример вызова функции для движения по вектору
    moveVector(45, 255);  // Движение под углом 45° со скоростью 255
    delay(2000);          // Движение в течение 2 секунд
    stopMotors();         // Остановка
    delay(1000);          // Задержка 1 секунда
    moveVector(-45, 255); // Движение под углом -45° со скоростью 255
    delay(2000);          // Движение в течение 2 секунд
    stopMotors();         // Остановка
}

// Функция для движения по вектору
void moveVector(int angle, int speed) {
    float radians = angle * (PI / 180); // Преобразование угла в радианы
    int leftSpeed = speed * (sin(radians) + 1) / 2;  // Установка скорости для левых моторов
    int rightSpeed = speed * (1 - sin(radians)) / 2; // Установка скорости для правых моторов

    // Настройка моторов
    if (angle >= 0) {
        // Поворот вправо
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        analogWrite(motor3Pin1, leftSpeed);
        digitalWrite(motor3Pin2, LOW);
        analogWrite(motor4Pin1, leftSpeed);
        digitalWrite(motor4Pin2, LOW);
    } else {
        // Поворот влево
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        analogWrite(motor3Pin1, rightSpeed);
        digitalWrite(motor3Pin2, LOW);
        analogWrite(motor4Pin1, rightSpeed);
        digitalWrite(motor4Pin2, LOW);
    }
}

// Функция для остановки всех моторов
void stopMotors() {
    digitalWrite(motor1Pin1, LOW);
    digitalWrite(motor1Pin2, LOW);
    digitalWrite(motor2Pin1, LOW);
    digitalWrite(motor2Pin2, LOW);
    digitalWrite(motor3Pin1, LOW);
    digitalWrite(motor3Pin2, LOW);
    digitalWrite(motor4Pin1, LOW);
    digitalWrite(motor4Pin2, LOW);
}
