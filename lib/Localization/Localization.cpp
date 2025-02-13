#include "Localization.h"


Localization::Localization()
{
}

void Localization::Init(ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, IMU *imu, Optical *optical)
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
    double xdif = posDif.deltaX;
    double ydif = posDif.deltaY;

    XYZ orientation = imu->GetOrientation();
    double rotation = orientation.z;

    x += (xdif * cos(rotation)) + (ydif * sin(rotation));
    y += (xdif * sin(rotation)) + (ydif * cos(rotation));

    bool fr = frontRightColor->GetDigital();
    bool fl = frontLeftColor->GetDigital();
    bool br = backRightColor->GetDigital();
    bool bl = backLeftColor->GetDigital();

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

    if (rotation > 270)
    {
        direction += 1;
    }
    else if (rotation > 180)
    {
        direction += 2;
    }
    else if (rotation > 90)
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
