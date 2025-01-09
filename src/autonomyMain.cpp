#include <Arduino.h>
#include "Autonomy.h"
//#include "Lidar.h"
//#include "ColorSensor.h"
#include "../test/CAN_test.cpp"
#include "TankDrive.h"


Autonomy controller;

Lidar frLidar;
Lidar flLidar;
Lidar blLidar;
Lidar brLidar;

ColorSensor frColor(A0);
ColorSensor flColor(A1);
ColorSensor brColor(A2);
ColorSensor blColor(A3);

TankDrive motors(1, 4, 2, 3);

void setup() {
  CAN_setup();

  Serial.begin(115200);

  while (!Serial) {}
  
  Serial.println("Serial Initailized!");
  

  //frLidar.Init();
  //flLidar.Init(Serial3);
  brLidar.Init(Serial3);
  blLidar.Init(Serial2);

  Serial.println("Lidars Initailized!");


  frColor.Init();
  flColor.Init();
  brColor.Init();
  blColor.Init();

  Serial.println("Color Sensors Initailized!");


  motors.Init();
  motors.StopAll();

  Serial.println("Motors Initailized!");


  controller.Init(&flLidar, &frLidar, &blLidar, &brLidar,
                  &flColor, &frColor, &blColor, &brColor,
                  &motors);

  Serial.println("Autonomy Init");
}

void loop() {
  static long long int last = millis();
  if (millis() - last > 100)
  {
    //motors.SetMotors(0, 0.1);
    last = millis();
    motors.KeepAlive(); 
  }

  // static long long int lidarLast = millis()-25;
  // if (millis() - lidarLast > 50)
  // {
  //   lidarLast = millis();
  //   Serial.print(blLidar.ReadDistance());
  //   Serial.print(" ");
  //   Serial.print(brLidar.ReadDistance());
  //   Serial.print(" ");
  //   Serial.println(flLidar.ReadDistance());
  // }
  
  

  controller.Loop();
}