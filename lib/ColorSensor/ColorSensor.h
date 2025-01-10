#include <Arduino.h>

#ifndef __COLOR_SENSOR_H__
#define __COLOR_SENSOR_H__

class ColorSensor
{
private:
    int analogPin = -1;
    int digitalPin = -1;

    int sensitivity = 2700;
public:
    ColorSensor(int analogPin = -1, int digitalPin = -1);
    ~ColorSensor() {};

    void Init();
    void SetSensitivity(int sensitivity);

    int GetAnalog();
    bool GetDigital();
};
#endif