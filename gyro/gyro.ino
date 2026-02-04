#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"
MPU6050 mpu;

uint8_t fifoBuffer[45];  // буфер
uint32_t timer;
void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);
  //Wire.setClock(1000000UL);   // разгоняем шину на максимум

  // инициализация DMP
  mpu.initialize();
  mpu.dmpInitialize();
  mpu.setDMPEnabled(true);
}

void loop() {
  if (millis()< 20000) {
    static uint32_t tmr;
    if (millis() - tmr >= 11) {  // таймер на 11 мс (на всякий случай)
      if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
        // переменные для расчёта (ypr можно вынести в глобал)
        Quaternion q;
        VectorFloat gravity;
        float euler[3];
        // расчёты
        mpu.dmpGetQuaternion(&q, fifoBuffer);
        mpu.dmpGetEuler(euler, &q);
        Serial.print("euler\t");
        Serial.print(180 - euler[0] * 180 / M_PI);  //180-
        Serial.println();
        tmr = millis();  // сброс таймера
      }
    }
  }else{
    static uint32_t tmr;
    if (millis() - tmr >= 11) {  // таймер на 11 мс (на всякий случай)
      if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
        // переменные для расчёта (ypr можно вынести в глобал)
        Quaternion q;
        VectorFloat gravity;
        float euler[3];
        // расчёты
        mpu.dmpGetQuaternion(&q, fifoBuffer);
        mpu.dmpGetEuler(euler, &q);
        Serial.print("euler111\t");
        Serial.print(180 - euler[0] * 180 / M_PI);  //180-
        Serial.println();
        tmr = millis();  // сброс таймера
      }
    }
  }
}
