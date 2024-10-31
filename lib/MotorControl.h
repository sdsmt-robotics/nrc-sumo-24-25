//#pragma once

#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>
#include "./Canfuncs/Canfunc.h"
#include "canUtils.h"
#include "SparkMax.h"
#include <SPI.h>

#define STAT_LED PB8

class MotorControl
{

    public:
        void Init();
        MotorControl(int motors);
        ~MotorControl();
        void StopAll();
        void KeepAlive();
        virtual void SetMotors(float omega, float xvel, float yvel) = 0;
        virtual void SetMotorVelocity(int CAN_ID, double val) = 0;

    protected:
        SparkMax **motorArr;
        int numMotors;
        int STAT_LED = 2;
};

#endif