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


void setSpeed1(int speed){        // функция скорости моторов
  if(speed>100)
    speed=100;
  else if(speed<-100)
    speed=-100;
  if(speed>0){
    digitalWrite(M1_1, LOW);    //Направление вращения мотора
    analogWrite(M1_2, int(speed));  //Скорость вращения мотора
  }
  else{
    digitalWrite(M1_2, LOW);    //Направление вращения мотора
    analogWrite(M1_1, int(speed*2));  //Скорость вращения мотора
  }
}

void setSpeed2(int speed){        // функция скорости моторов
  if(speed>100)
    speed=100;
  else if(speed<-100)
    speed=-100;
  if(speed>0){
    digitalWrite(M2_1, LOW);    //Направление вращения мотора
    analogWrite(M2_2, int(speed));  //Скорость вращения мотора
  }
  else{
    digitalWrite(M2_2, LOW);    //Направление вращения мотора
    analogWrite(M2_1, int(speed*2));  //Скорость вращения мотора
  }
}

void setSpeed3(int speed){        // функция скорости моторов
  if(speed>100)
    speed=100;
  else if(speed<-100)
    speed=-100;
  if(speed>0){
    digitalWrite(M3_1, LOW);    //Направление вращения мотора
    analogWrite(M3_2, int(speed));  //Скорость вращения мотора
  }
  else{
    digitalWrite(M3_2, LOW);    //Направление вращения мотора
    analogWrite(M3_1, int(speed*2));  //Скорость вращения мотора
  }

}void setSpeed4(int speed){        // функция скорости моторов
  if(speed>100)
    speed=100;
  else if(speed<-100)
    speed=-100;
  if(speed>0){
    digitalWrite(M4_1, LOW);    //Направление вращения мотора
    analogWrite(M4_2, int(speed));  //Скорость вращения мотора
  }
  else{
    digitalWrite(M4_2, LOW);    //Направление вращения мотора
    analogWrite(M4_1, int(speed*2));  //Скорость вращения мотора
  }
}




/*otor motor1;
Motor motor2;
Motor motor3;
Motor motor4;*/



void setup() {
  Serial.begin(115200);
  // put your setup code here, to run once:
  /*motor1.port1 = M1_1;
  motor1.port2 = M1_2;
  motor2.port1 = M2_1;
  motor2.port2 = M2_2;
  motor3.port1 = M3_1;
  motor3.port2 = M3_2;
  motor4.port1 = M4_1;
  motor4.port2 = M4_2;*/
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
  /*float speedMotor = 250 * cosf(0.785398 + 1.57); //45
  speedMotor = speedMotor;
  Serial.println(speedMotor);
  setSpeed1(speedMotor);
  setSpeed2(-speedMotor);
  setSpeed3(-speedMotor);
  setSpeed4(speedMotor);*/
  goAngle(0,50);
  delay(1);
}
