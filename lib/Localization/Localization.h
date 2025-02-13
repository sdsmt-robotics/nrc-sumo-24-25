#include "math.h"
#include "ColorSensor.h"
#include "IMU.h"
#include "Optical.h"

#ifndef __LOCALIZATION_H__
#define __LOCALIZATION_H__

#define FOOT 30.48

class Localization
{
private:
    ColorSensor *frontLeftColor; 
    ColorSensor *frontRightColor;
    ColorSensor *backLeftColor;
    ColorSensor *backRightColor;

    IMU *imu;

    Optical *optical;
public:
    // Note this is 4 ft in cm
    double x;
    double y;

    Localization(ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, IMU *imu, Optical *optical);
    ~Localization() {};

    void Init();
    void Reset();
    void Loop();
};
#endif