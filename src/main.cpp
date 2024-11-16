#include <Arduino.h>
// #include <SPI.h>
// #include "../lib/TankDrive.h"
#include "../test/CAN_test.cpp"
#include "KeyboardController.h"


// put function declarations here:
//TankDrive motors(4);
KeyboardController controller;



void setup() {
  CAN_setup();

  Serial.begin(115200);

  // motors.Init();
  controller.Init();

  // // put your setup code here, to run once:
  // if (!canInit())
  // {
  //   Serial.println("Failed to init CAN!");
  // }

  // Serial.println("CAN BUS Shield Init OK!");

  // motors.Init();
}

void loop() {
  // put your main code here, to run repeatedly:
  // for (int i=0; i<1000; i++)
  // {
  //   motors.SetMotors(0, i, 0);
  // }
  // CAN_loop();
  controller.Loop();
}

// put function definitions here:

