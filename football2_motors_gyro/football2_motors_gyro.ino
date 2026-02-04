#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"
MPU6050 mpu;

uint8_t fifoBuffer[45];         // буфер
uint32_t timer;
float angleGyro;
float errAngleGyro;

//Порты управления моторами
#define M1_1 8
#define M1_2 9
#define M2_1 4
#define M2_2 5
#define M3_1 6
#define M3_2 7
#define M4_1 10
#define M4_2 11

//коэффициенты
#define KP 0.8  //Пропрц.коэф.
#define KD 20.0 //Диф.коэф. 
#define KC 0.0001//Куб.коэф.
double err_old = 0;     //Кубическая составляющая

//Порт управления солиноидом
#define pinsolin 9

#define OTLADKA 2
/*Макрос отладки 
  0-рабочий режим
  1-проверка моторов
  2-проверка датчиков
*/

class Motor {
  private:
    int speedMotor;
  public:
    int port1;  //порт мотора
    int port2;  //порт мотора

    void setSpeed(int speed){        // функция скорости моторов
      if(speed>0){
        digitalWrite(port1, LOW);    //Направление вращения мотора
        analogWrite(port2, min(speed, 220));  //Скорость вращения мотора
      }
      else{
        digitalWrite(port2, LOW);    //Направление вращения мотора
        analogWrite(port1, min(-speed, 220));  //Скорость вращения мотора
      }
    }
};


Motor motor1;
Motor motor2;
Motor motor3;
Motor motor4;



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);
  //Wire.setClock(1000000UL);   // разгоняем шину на максимум

  // инициализация DMP
  mpu.initialize();
  mpu.dmpInitialize();
  mpu.setDMPEnabled(true);
  
  #if OTLADKA==0 
    while(millis() < 20000){
      colibrateGyro();
    }
  #elif OTLADKA==2
    while(millis() < 20000){
      colibrateGyro();
    }
  #endif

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
  #if OTLADKA==0
    while(millis() < 22000){
      goAngle(0, 0, 100);
      readGyro();
    }
    while(millis() < 24000){
      goAngle(90, 0, 100);
      readGyro();
    }
    while(millis() < 26000){
      goAngle(180, 0, 100);
      readGyro();
    }
    while(millis() < 28000){
      goAngle(-90, 0, 100);
      readGyro();
    }
    motor1.setSpeed(0); //m1
    motor2.setSpeed(0); //m2
    motor3.setSpeed(0); //m3
    motor4.setSpeed(0); // m4
  #elif OTLADKA==1
    motor1.setSpeed(100); //m1
    motor2.setSpeed(100); //m2
    motor3.setSpeed(100); //m3
    motor4.setSpeed(100); // m4
  #elif OTLADKA==2
    readGyro();
  #endif
}
