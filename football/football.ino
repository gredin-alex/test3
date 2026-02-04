//Порты управления моторами
#define M1_1 8 //8 ??????????
#define M1_2 9 //9 99999999
#define M2_1 4
#define M2_2 5
#define M3_1 6 
#define M3_2 7
#define M4_1 10 //10
#define M4_2 11 //11

//коэффициенты
#define KP 3.6  //Пропрц.коэф.
#define KD 3300.0 //Диф.коэф. 
#define KC 0.0001//Куб.коэф.12

//Порт управления солиноидом
#define solin 9

class Motor {
  private:
    int speedMotor;
  public:
    int port1;  //порт мотора
    int port2;  //порт мотора

    void setSpeed(int speed){        // функция скорости моторов
      if(speed>100)
        speed=100;
      else if(speed<-100)
        speed=-100;
      if(speed>0){
        digitalWrite(port1, LOW);    //Направление вращения мотора
        analogWrite(port2, int(speed*1.8));  //Скорость вращения мотора
      }
      else{
        digitalWrite(port2, LOW);    //Направление вращения мотора
        analogWrite(port1, speed);  //Скорость вращения мотора
      }
    }
};


Motor motor1;
Motor motor2;
Motor motor3;
Motor motor4;



void setup() {
  // put your setup code here, to run once:
  motor1.port1 = M1_1;
  motor1.port2 = M1_2;
  motor2.port1 = M2_1;
  motor2.port2 = M2_2;
  motor3.port1 = M3_1;
  motor3.port2 = M3_2;
  motor4.port1 = M4_1;
  motor4.port2 = M4_2;
}

void loop() {
  //digitalWrite(M1_1, LOW);    //Направление вращения мотора
  /*digitalWrite(M1_1, LOW);    //Направление вращения мотора //1
  digitalWrite(M2_1, LOW);    //Направление вращения мотора  //2
  digitalWrite(M2_2, LOW);    //Направление вращения мотора //2
  digitalWrite(M3_1, LOW);    //Направление вращения мотора //3
  digitalWrite(M3_2, LOW);    //Направление вращения мотора //3
  digitalWrite(M4_1, LOW);    //Направление вращения мотора //4
  digitalWrite(M4_2, LOW);    //Направление вращения мотора //4
  analogWrite(M1_2, 100);*/
  /*motor1.setSpeed(-100);
  motor2.setSpeed(-100);
  motor3.setSpeed(-100);
  motor4.setSpeed(-100);*/
  //delay(1000);
  goAngle(0, 50);
  delay(1);
}
