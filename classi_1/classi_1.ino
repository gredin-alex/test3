#define M1_1 1
#define M1_2 2
#define M2_1 3
#define M2_2 4
#define M3_1 5
#define M3_2 6
#define M4_1 7
#define M4_2 8

class Motor {
  public:
    int port1;  //порт мотора
    int port2;  //порт мотора

    void setSpeed(int speed) {  // функция скорости моторов
      if (speed > 0) {
        digitalWrite(port1, LOW);   //Направление вращения мотора
        analogWrite(port2, speed);  //Скорость вращения мотора
      } else {
        digitalWrite(port2, LOW);   //Направление вращения мотора
        analogWrite(port1, speed);  //Скорость вращения мотора
      }
    }
};

Motor motor1;

void setup() {
  motor1.port1 = M1_1;
  motor1.port2 = M1_2;
}

void loop() {
  // put your main code here, to run repeatedly:
  motor1.setSpeed(255);
}
