void colibrateGyro(){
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
      Serial.print("calEuler\t");
      errAngleGyro = (180-euler[0] * 180 / M_PI);
      Serial.print(errAngleGyro);//180- 
      Serial.println();
      tmr = millis();  // сброс таймера
    }
  }
}
void readGyro(){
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
      //Serial.print("euler\t");
      angleGyro = (180-euler[0] * 180 / M_PI) - errAngleGyro;
      //if(angleGyro > 180){
      //  angleGyro -= 180;
      /*else if(angleGyro < -360){
        angleGyro += 360;
      }*/
      //Serial.print(angleGyro);//180- 
      //Serial.println();
      tmr = millis();  // сброс таймера
      Serial.print(angleGyro);
      Serial.print("\t");
      Serial.println(errAngleGyro);
    }
  }
}