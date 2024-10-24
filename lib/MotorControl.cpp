#include "MotorControl.h"
#include <SPI.h>


void MotorControl::KeepAlive()
{
    FrcMotorController::sendKeepAlive();
}


void MotorControl::StopAll()
{
    // Slow drive motors incrementally and stop steer
    for(int i=0; i<numMotors; i++)
        motorArr[i]->setPower(0.0);
}

MotorControl::MotorControl(int motors)
{
    numMotors = motors;
    motorArr = new SparkMax*[numMotors];
}

MotorControl::~MotorControl()
{
    delete[] motorArr;
}


/* Initialize a can sender and clear faults */
void MotorControl::Init()
{
    // Add the sender and receiver for the CAN communications.
    FrcMotorController::addCanSender(canSend);
   // motor1.addCanReceiver(CAN_INT_PIN, canReceive); //stops working when connected to CAN

    // Clear faults    
    for(int i=0; i<numMotors; i++)
    {
        delay(50);
        motorArr[i]->clearFaults();
    }
    delay(50);
    FrcMotorController::sendKeepAlive();

    pinMode(STAT_LED, OUTPUT);
    digitalWrite(STAT_LED, HIGH);
}