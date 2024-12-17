#ifndef TANK_DRIVE_H
#define TANK_DRIVE_H

#include "MotorControl.h"
#define RPM_CONVERT 9.549297

class TankDrive : public MotorControl
{
    public:
        TankDrive(int frontLeftCanID = 1, int frontRightCanID = 2, int backLeftCanID = 3, int backRightCanID = 4);
        using MotorControl::Init;
        using MotorControl::KeepAlive;
        void SetMotors(float angle, float xvel, float yvel = 0);
        void SetMotorPower(int CAN_ID, double val);
        void SetMotorVelocity(int CAN_ID, double val);

    private:
        SparkMax motor1;
        SparkMax motor2;
        SparkMax motor3;
        SparkMax motor4;

        int FRONT_LEFT = 1;
        int FRONT_RIGHT = 4;
        int BACK_LEFT = 2;
        int BACK_RIGHT = 3;
};

#endif