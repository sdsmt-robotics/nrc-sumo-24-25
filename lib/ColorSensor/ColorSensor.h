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

ColorSensor::ColorSensor(int analogPin, int digitalPin)
{
    this->analogPin = analogPin;
    this->digitalPin = digitalPin;
}

inline void ColorSensor::Init()
{
    pinMode(digitalPin, INPUT);
    pinMode(analogPin, INPUT);
}

inline int ColorSensor::GetAnalog()
{
    if (analogPin == -1) return -1;
    return analogRead(analogPin);
}

inline bool ColorSensor::GetDigital()
{
    if (digitalPin == -1) return false;
    return digitalRead(digitalPin);
}
#endif