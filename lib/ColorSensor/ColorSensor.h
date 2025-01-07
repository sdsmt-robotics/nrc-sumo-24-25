#include <Arduino.h>

#ifndef __COLOR_SENSOR_H__
#define __COLOR_SENSOR_H__

class ColorSensor
{
private:
    int analogPin = -1;
    int digitalPin = -1;
public:
    ColorSensor(int analogPin = -1, int digitalPin = -1);
    ~ColorSensor() {};

    void Init();

    int GetAnalog();
    bool GetDigital();
};
#endif