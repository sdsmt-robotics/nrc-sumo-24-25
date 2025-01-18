#include <Arduino.h>
#include "Autonomy.h"
//#include "Average.h"
//#include "Lidar.h"
//#include "ColorSensor.h"
#include "../test/CAN_test.cpp"
#include "TankDrive.h"


Autonomy controller;

Lidar frLidar;
Lidar flLidar;
Lidar blLidar;
Lidar brLidar;

//Average<AVERAGE_SIZE> frAverage;
//Average<AVERAGE_SIZE> flAverage;
//Average<AVERAGE_SIZE> brAverage;
//Average<AVERAGE_SIZE> blAverage;


ColorSensor frColor(A0);
ColorSensor flColor(A1);
ColorSensor brColor(A2);
ColorSensor blColor(A3);

TankDrive motors(1, 4, 2, 3);

void setup() {
  //CAN_setup();

  Serial.begin(115200);

  while (!Serial) {}
  
  Serial.println("Serial Initailized!");
  

  //frLidar.Init(9, 10);
  //flLidar.Init(11, 12);
  frLidar.Init(9, 8);
  flLidar.Init(Serial2);
  // brLidar.Init(Serial3);
  // blLidar.Init(Serial2);

  Serial.println("Lidars Initailized!");


  frColor.Init();
  flColor.Init();
  brColor.Init();
  blColor.Init();

  Serial.println("Color Sensors Initailized!");

  canInit();
  motors.Init();
  motors.StopAll();

  Serial.println("Motors Initailized!");


  //controller.Init(&flAverage, &frAverage, &blAverage, &brAverage,
  //                &flColor, &frColor, &blColor, &brColor,
  //                &motors);

  controller.Init(&flLidar, &frLidar, &blLidar, &brLidar,
                 &flColor, &frColor, &blColor, &brColor,
                 &motors);

  Serial.println("Autonomy Init");

  pinMode(A4, INPUT);
  pinMode(A5, INPUT);
}

void loop() {
  static long long int last = millis();
  if (millis() - last > 100)
  {
    last = millis();
    motors.KeepAlive(); 
    //motors.SetMotors(0, 0.1);
  }

  // static long long int lidarLast = millis();
  // if (millis() - lidarLast > 50)
  // {
  //   int frVal = analogRead(A4);
  //   frVal = frVal > 720 ? 720 : frVal;
  //   frAverage.AddNumber(map(frVal, 0, 720, 0, 255));

    
  //   int flVal = analogRead(A5);
  //   flVal = flVal > 720 ? 720 : flVal;
  //   flAverage.AddNumber(map(flVal, 0, 720, 0, 255));
  // }
  
  
  static long long int lastController = millis();
  if (millis() - lastController > 150)
  {
    lastController = millis();
    controller.Loop();
  }
}