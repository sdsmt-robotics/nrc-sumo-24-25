#include "TankDrive.h"

TankDrive::TankDrive(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID) : MotorControl(4), motor1(1), motor2(2), motor3(3), motor4(4)
{
    this->FRONT_LEFT = frontLeftCanID;
    this->FRONT_RIGHT = frontRightCanID;
    this->BACK_LEFT = backLeftCanID;
    this->BACK_RIGHT = backRightCanID;

    motorArr[0] = &motor1;
    motorArr[1] = &motor2;
    motorArr[2] = &motor3;
    motorArr[3] = &motor4;
}

void TankDrive::SetMotors(float omega, float xvel, float yvel)
{
    float leftWheel = 0, rightWheel = 0;

    // If neg velocity switch angle 180 deg  
    omega = xvel < 0 ? omega + 180 : omega;
    
    // Map velocity -1 to 1 then invert negative velocity
    float actualVel = (xvel > 1) ? 1 : ((xvel < -1) ? -1 : xvel);
    actualVel = actualVel < 0 ? -actualVel : actualVel;  

    // Map omega back to 0-360
    while (omega < 0)
    {
        omega += 360;
    }
    while (omega > 360)
    {
        omega -= 360;
    }


    if (omega<90)
    {
        leftWheel = (45-omega)/45;
        rightWheel = 1;
    }
    else if (omega<180)
    {
        leftWheel = -1;
        rightWheel = (135-omega)/45;
    }
    else if (omega<270)
    {
        leftWheel = (omega-225)/45;
        rightWheel = -1;
    }
    else 
    {
        leftWheel = 1;
        rightWheel = (omega-315)/45;
    }


    SetMotorPower(FRONT_LEFT, leftWheel*xvel*-1);
    SetMotorPower(FRONT_RIGHT, rightWheel*xvel);

    SetMotorPower(BACK_LEFT, leftWheel*xvel*-1);
    SetMotorPower(BACK_RIGHT, rightWheel*xvel);

}

void TankDrive::SetMotorPower(int CAN_ID, double val)
{
    // Limits
    if(val > 0.6)
        val = 0.6;
    if (val < -0.6)
        val = -0.6;

    // set power
    motorArr[CAN_ID-1]->setPower(val);
}



/* Set velocity for motor in RPM */
void TankDrive::SetMotorVelocity(int CAN_ID, double val)
{
    motorArr[CAN_ID-1]->setPidSlot(0);

    //adjust incrementally
    // if(val > current_velocity)
    //     current_velocity += 50;
    // else if (val < current_velocity)
    //     current_velocity -= 50;
    
    // motorArr[CAN_ID-1]->setVelocity(current_velocity);
    motorArr[CAN_ID-1]->setVelocity(val);
}

