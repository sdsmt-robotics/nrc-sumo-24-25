#include "Localization.h"

#define UNITS_PER_CM 229.7885

Localization::Localization()
{
}

void Localization::Init(ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, IMU *imu, OpticalSensor *optical)
{
    this->frontLeftColor = frontLeftColor;
    this->frontRightColor = frontRightColor;
    this->backLeftColor = backLeftColor;
    this->backRightColor = backRightColor; 
    
    this->imu = imu;

    this->optical = optical;
    
    Reset();
}

void Localization::Reset()
{
    // Note this is 4 ft in cm
    x = 4*FOOT;
    y = 4*FOOT;
}

void Localization::Loop()
{
    OpticalData posDif = optical->GetData();
    double xdif = posDif.deltaX / UNITS_PER_CM;
    double ydif = posDif.deltaY / UNITS_PER_CM;

    XYZ orientation = imu->GetOrientation();
    omega = orientation.x;
    while (omega > 360)
    {
        omega -= 360;
    }
    

    x += (xdif * cos(omega)) + (ydif * sin(omega));
    y += (xdif * sin(omega)) + (ydif * cos(omega));
    

    bool fr = frontRightColor->GetDigital();
    bool fl = frontLeftColor->GetDigital();
    bool br = backRightColor->GetDigital();
    bool bl = backLeftColor->GetDigital();

    // If a color sensor is hit do some calculations to figure out
    // Which line we hit and reset x/y accordingly
    if (fr||fl||br||bl)
    {
        int direction = 0;
        
        if (fr)
        {
            direction += 1;
        }
        else if (fl)
        {
            direction += 0;
        }
        else if (br)
        {
            direction += 2;
        }
        else if (bl)
        {
            direction += 3;
        }

        if (omega > 270)
        {
            direction += 1;
        }
        else if (omega > 180)
        {
            direction += 2;
        }
        else if (omega > 90)
        {
            direction += 3;
        }
        else
        {
            direction += 0;
        }

        direction = direction % 4;

        switch (direction)
        {
        case 0:
            x = 0;
            break;
        case 1:
            y = 8*FOOT;
            break;
        case 2:
            x = 8*FOOT;
            break;
        case 3:
            y = 0;
            break;
        
        default:
            break;
        }
    }
    
}
