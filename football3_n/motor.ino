void goAngle(float angle, int speed) {
  angle = 90;
  angle *= 0.017453;
  float speedMotor = 250 * cosf(0.785 + angle); //45 2,36
  float speedMotor2 = 250 * cosf(2.36 + angle);
  setSpeed1(speedMotor);
  setSpeed2(-speedMotor);
  setSpeed3(speedMotor2);
  setSpeed4(-speedMotor2);
  Serial.print(speedMotor);
  Serial.println(speedMotor2);
}

void pinsolin(bool flag){ 
  digitalWrite(solin, flag); 
}

