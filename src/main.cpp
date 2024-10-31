#include <Arduino.h>
#include <SPI.h>
#include "../lib/TankDrive.h"


// put function declarations here:
TankDrive motors(4);
SPIClass can(PA#, PA#, PA#)

void setup() {
  // put your setup code here, to run once:
  if (!canInit(&canSPI))
  {
    Serial.println("Failed to init CAN!");
    while (!canInit(&canSPI))
    {
      Serial.println("Failed to init CAN!");
    }
  }
motors.Init();
}

void loop() {
  // put your main code here, to run repeatedly:
    for (int i=0; i<1000; i++)
    {
      motors.SetMotors(0, i, 0);
    }
}

// put function definitions here:
