#include "ColorSensor.h"

ColorSensor::ColorSensor(int analogPin, int digitalPin)
{
    this->analogPin = analogPin;
    this->digitalPin = digitalPin;
}

void ColorSensor::Init()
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

void ColorSensor::SetSensitivity(int sensitivity)
{
    this->sensitivity = sensitivity;
}

int ColorSensor::GetAnalog()
{
    if (analogPin == -1) return -1;
    return analogRead(analogPin);
}

bool ColorSensor::GetDigital()
{
    if (digitalPin == -1) {
        return GetAnalog() > sensitivity;
    }
    return digitalRead(digitalPin);
}
