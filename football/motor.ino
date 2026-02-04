void goAngle(int angle, int speed) {
  int speedMotor;
  angle = 90;
  angle *= 0.017453;
  speedMotor = speed * cos(0.785398 + angle); //45
  motor1.setSpeed(speedMotor);
  motor2.setSpeed(-speedMotor);
  motor3.setSpeed(-speedMotor);
  motor4.setSpeed(speedMotor);
}

void pinsolin(bool flag){ 
  digitalWrite(solin, flag); 
}

