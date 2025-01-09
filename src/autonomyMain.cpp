#include <Arduino.h>
#include "Autonomy.h"
//#include "Lidar.h"
//#include "ColorSensor.h"
#include "../test/CAN_test.cpp"
#include "TankDrive.h"


// Autonomy controller;

// Lidar frLidar(10,11);
// Lidar flLidar(8,9);
Lidar blLidar(4,5);
// Lidar brLidar(6,7);

// ColorSensor frColor(A0);
// ColorSensor flColor(A1);
// ColorSensor brColor(A2);
// ColorSensor blColor(A3);

// TankDrive motors(1, 4, 2, 3);

void setup() {
  CAN_setup();

  Serial.begin(115200);

  while (!Serial) {}
  
  Serial.println("Serial Initailized!");
  

  //frLidar.Init();
  //flLidar.Init();
  //brLidar.Init();
  blLidar.Init();

  Serial.println("Lidars Initailized!");


  // frColor.Init();
  // flColor.Init();
  // brColor.Init();
  // blColor.Init();

  // Serial.println("Color Sensors Initailized!");


  // motors.Init();

  // Serial.println("Motors Initailized!");


  // controller.Init(&flLidar, &frLidar, &blLidar, &brLidar,
  //                 &flColor, &frColor, &blColor, &brColor,
  //                 &motors);

  // Serial.println("Autonomy Init");
}

void loop() {
  // static int last = millis();
  // if (millis() - last > 50)
  // {
  //   motors.SetMotors(0, 0.1);
  //   last = millis();
  // }

  static int lidarLast = millis();
  if (millis() - lidarLast > 250)
  {
    lidarLast = millis();
    Serial.println(blLidar.ReadDistance());
  }
  
  // motors.KeepAlive(); 
  

  //controller.Loop();
}