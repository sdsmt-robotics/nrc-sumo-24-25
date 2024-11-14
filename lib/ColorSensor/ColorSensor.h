#ifndef __COLOR_SENSOR_H__
#define __COLOR_SENSOR_H__
#include <Arduino.h>

class ColorSensor
{
private:
    int analogPin = -1;
    int digitalPin = -1;
public:
    ColorSensor(int analogPin, int digitalPin);
    ~ColorSensor() {};

    void Init();

    int GetAnalog();
    bool GetDigital();
};

ColorSensor::ColorSensor(int analogPin = -1, int digitalPin = -1)
{
    this->analogPin = analogPin;
    this->digitalPin = digitalPin;
}

inline void ColorSensor::Init()
{
    if (digitalPin >= 0 )
    {
        pinMode(digitalPin, INPUT);
    }
    if (analogPin >= 0)
    {
        pinMode(analogPin, INPUT);
    }
}

inline int ColorSensor::GetAnalog()
{
    if (analogPin == -1) return -1;
    return analogRead(analogPin);
}

inline bool ColorSensor::GetDigital()
{
    if (digitalPin == -1) {
        return GetAnalog() > 2700;
    }
    return digitalRead(digitalPin);
}
#endif