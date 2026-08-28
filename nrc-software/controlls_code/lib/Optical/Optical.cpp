#include "Optical.h"

OpticalSensor::OpticalSensor(int opticalPin): flow(opticalPin)
{
    this->opticalPin = opticalPin;
}

OpticalSensor::~OpticalSensor()
{
}

void OpticalSensor::Init()
{
    // SPI.begin();
    
    if (!flow.begin()) {
        Serial.println("Initialization of the flow sensor failed");
        while(1) { }
    }
}

OpticalData OpticalSensor::GetData()
{
    int16_t deltaX = 0;
    int16_t deltaY = 0;
    flow.readMotionCount(&deltaX, &deltaY);

    // sensor.readMotion(deltaX, deltaY, gotMotion); 
    return OpticalData(deltaX, deltaY);
}