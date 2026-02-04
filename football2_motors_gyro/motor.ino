void goAngle(float angle, float seeAngle, int speed) {//угол на который надо поехать по гироскопу, скорость
  float speedMotor1 = 0, speedMotor2 = 0;
  float err = 0, speedRotate = 0;
  err = angleGyro - seeAngle;
  speedRotate = PDcube(err);
  angle *= 0.017453;
  speedMotor1 = speed * cosf(0.785 + angle)/* + speedRotate*/; //45
  speedMotor2 = speed * cosf(2.36 + angle)/* - speedRotate*/;//45
  motor1.setSpeed(speedMotor1 - speedRotate);
  motor2.setSpeed(-speedMotor1 - speedRotate);
  motor3.setSpeed(speedMotor2 - speedRotate);
  motor4.setSpeed(-speedMotor2 - speedRotate);
  //Serial.println(speedRotate);
}

void solin(bool flag){ 
  digitalWrite(pinsolin, flag); 
}

