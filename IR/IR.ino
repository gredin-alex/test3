#include "HTInfraredSeeker.h"
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"

InfraredSeeker IRSeeker;
MPU6050 mpu;

bool DMPReady = false; 
uint8_t devStatus; 
volatile bool MPUInterrupt = false;
uint8_t MPUIntStatus;
uint16_t packetSize;

void DMPDataReady() {
  MPUInterrupt = true;
} 

void EnableDMP(){

  Wire.begin();
  Wire.setClock(400000); 
  
  Serial.println(F("Initializing I2C devices..."));
  mpu.initialize();
  pinMode(2, INPUT);

  /*Verify connection*/
  Serial.println(F("Testing MPU6050 connection..."));
  if(mpu.testConnection() == false){
    Serial.println("MPU6050 connection failed");
    while(true);
  }
  else {
    Serial.println("MPU6050 connection successful");
  }

  Serial.println(F("Initializing DMP..."));
  devStatus = mpu.dmpInitialize();

  
  mpu.setXGyroOffset(0);
  mpu.setYGyroOffset(0);
  mpu.setZGyroOffset(0);
  mpu.setXAccelOffset(0);
  mpu.setYAccelOffset(0);
  mpu.setZAccelOffset(0);

  
  if (devStatus == 0) {
    mpu.CalibrateAccel(6); 
    mpu.CalibrateGyro(6);
    Serial.println("These are the Active offsets: ");
    mpu.PrintActiveOffsets();
    Serial.println(F("Enabling DMP..."));   
    mpu.setDMPEnabled(true);

    Serial.print(F("Enabling interrupt detection (Arduino external interrupt "));
    Serial.print(digitalPinToInterrupt(2));
    Serial.println(F(")..."));
    attachInterrupt(digitalPinToInterrupt(2), DMPDataReady, RISING);
    MPUIntStatus = mpu.getIntStatus();

    
    Serial.println(F("DMP ready! Waiting for first interrupt..."));
    DMPReady = true;
    packetSize = mpu.dmpGetFIFOPacketSize(); 
  } 
  else {
    Serial.print(F("DMP Initialization failed (code ")); 
    Serial.print(devStatus);
    Serial.println(F(")"));

  }
}

void setup() {
  pinMode(A14, OUTPUT);
  digitalWrite(A14, 1);
  delay(200);

  Serial.begin(9600);   

  //EnableDMP();

  Serial.println("Init...");
  IRSeeker.Initialize();
}

void loop() {
  InfraredResult IRData = IRSeeker.ReadAC();
  Serial.print("Direction: ");
  Serial.print((IRData.Direction-5)*30);
  Serial.print(", strenght: ");
  Serial.println(233-IRData.Strength);
}