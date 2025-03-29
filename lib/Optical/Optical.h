#ifndef __OPTICAL_H__
#define __OPTICAL_H__
#include "Bitcraze_PMW3901.h"

#ifdef DUEUSB
  #define Serial SerialUSB
#endif



struct OpticalData
{
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    // bool gotMotion = false;

    OpticalData(int16_t deltaX, int16_t deltaY)//, bool gotMotion)
    {
        this->deltaX = deltaX;
        this->deltaY = deltaY;
        // this->gotMotion = gotMotion;
    }
};

class Optical
{
private:
    int opticalPin = 10;
    Bitcraze_PMW3901 flow;
public:
    Optical(int opticalPin);
    ~Optical();

    void Init();
    OpticalData GetData();
};

Optical::Optical(int opticalPin): flow(opticalPin)
{
    this->opticalPin = opticalPin;
}

Optical::~Optical()
{
}

inline void Optical::Init()
{
    // SPI.begin();
    
    if (!flow.begin()) {
        Serial.println("Initialization of the flow sensor failed");
        while(1) { }
    }
}

inline OpticalData Optical::GetData()
{
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    flow.readMotionCount(&deltaX, &deltaY);

    // sensor.readMotion(deltaX, deltaY, gotMotion); 
    return OpticalData(deltaX, deltaY);
}
#endif
