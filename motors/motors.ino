#define M1_1 5
#define M1_2 6
#define M2_1 10
#define M2_2 11
#define M3_1 5
#define M3_2 6
#define M4_1 10
#define M4_2 11

void motor1(int speed) //Управление моторами 
{
  if(speed1>255){
    digitalWrite(M1_1, HIGH);   //Направление вращения мотора
    analogWrite (M1_2, 255-speed1);     //Скорость вращения мотора
  }else{
    digitalWrite(M1_2, HIGH);   //Направление вращения мотора
    analogWrite (M1_1, 255+speed1);     //Скорость вращения мотора
  }
}
void motor2(int speed) //Управление моторами 
{
  if(speed2>255){
    digitalWrite(M2_1, HIGH);   //Направление вращения мотора
    analogWrite (M2_2, 255-speed2);     //Скорость вращения мотора
  }else{
    digitalWrite(M2_2, HIGH);   //Направление вращения мотора
    analogWrite (M2_1, 255+speed2);     //Скорость вращения мотора
  }
}
void motor3(int speed) //Управление моторами 
{
  if(speed3>255){
    digitalWrite(M3_1, HIGH);   //Направление вращения мотора
    analogWrite (M3_2, 255-speed3);     //Скорость вращения мотора
  }else{
    digitalWrite(M3_2, HIGH);   //Направление вращения мотора
    analogWrite (M3_1, 255+speed3);     //Скорость вращения мотора
  }
}
void motor4(int speed) //Управление моторами 
{
  if(speed4>255){
    digitalWrite(M4_1, HIGH);   //Направление вращения мотора
    analogWrite (M4_2, 255-speed4);     //Скорость вращения мотора
  }else{
    digitalWrite(M4_2, HIGH);   //Направление вращения мотора
    analogWrite (M4_1, 255+speed4);     //Скорость вращения мотора
  }  
}

void set_angle(angle, speed){
  
  if(angle<=45 || angle>=-135){
    motor1(angle/45*speed);
    motor3(angle/45*speed);  
  }else if(angle>90){
    motor1((angle-135)/90*speed);
    motor3((angle-135)/90*speed);
  }else{
    motor1(-((abs(angle)-180)/90*speed));
    motor3(-((abs(angle)-180)/90*speed));
  }

  motor2(angle/-180*speed);
}


void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
