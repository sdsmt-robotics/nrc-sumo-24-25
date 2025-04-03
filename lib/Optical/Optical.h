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

class OpticalSensor
{
private:
    int opticalPin = 10;
    Bitcraze_PMW3901 flow;
public:
    OpticalSensor(int opticalPin);
    ~OpticalSensor();

    void Init();
    OpticalData GetData();
};
#endif
