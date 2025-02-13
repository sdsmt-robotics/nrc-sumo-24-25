#ifndef __OPTICAL_H__
#define __OPTICAL_H__
#include <Arduino.h>
#include "pmw3901.hpp"
#include <SPI.h>

struct OpticalData
{
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    bool gotMotion = false;

    OpticalData(int16_t deltaX, int16_t deltaY, bool gotMotion)
    {
        this->deltaX = deltaX;
        this->deltaY = deltaY;
        this->gotMotion = gotMotion;
    }
};

class Optical
{
private:
    int opticalPin = -1;
    static PMW3901 sensor;
public:
    Optical(int opticalPin);
    ~Optical();

    void Init(SPIClass spi);
    OpticalData GetData();
};

Optical::Optical(int opticalPin)
{
    this->opticalPin = opticalPin;
}

Optical::~Optical()
{
}

inline void Optical::Init(SPIClass spi)
{
    SPI.begin();

    if (!sensor.begin(spi, opticalPin))
    {   
        while(true) { 
            Serial.println("Initialization of the flow sensor failed");
            delay(500);
        }
    }
}

inline OpticalData Optical::GetData()
{
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    bool gotMotion = false;

    sensor.readMotion(deltaX, deltaY, gotMotion); 
    return OpticalData(deltaX, deltaY, gotMotion);
}
#endif
