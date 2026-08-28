#include "math.h"
#include "ColorSensor.h"
#include "IMU.h"

#ifndef __OPTICAL_H__
#include "Optical.h"
#endif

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

    OpticalSensor *optical;
public:
    // Note this is 4 ft in cm
    double x;
    double y;
    double omega;

    Localization();
    ~Localization() {};

    void Init(ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, IMU *imu, OpticalSensor *optical);
    void Reset();
    void Loop();
};
#endif