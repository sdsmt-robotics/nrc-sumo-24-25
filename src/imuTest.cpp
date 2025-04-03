#include <Arduino.h>
#include "IMU.h"

IMU imuSensor;

void setup() {
  Serial.begin(115200);

  while (!Serial) {}
  
  Serial.println("Serial Initailized!");
  imuSensor.Init();
  
  Serial.println("IMU Initailized!");
}

void loop() {
  auto xyz = imuSensor.GetOrientation();
  Serial.print(xyz.x);
  Serial.print(", ");
  Serial.print(xyz.y);
  Serial.print(", ");
  Serial.println(xyz.z);
}