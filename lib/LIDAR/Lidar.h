#ifndef __LIDAR_H__
#define __LIDAR_H__

#include <Arduino.h>
#ifdef DUE

#else
#ifndef ESP32
#include <SoftwareSerial.h>
#endif
#endif
//#include <TFMPlus.h>
#include "TFMini.h"

class Lidar
{
private:   
    // Initialize variables
    int16_t tfDist = 0;    // Distance to object in centimeters
    int16_t tfFlux = 0;    // Strength or quality of return signal
    int16_t tfTemp = 0;    // Internal temperature of Lidar sensor chip
    
    TFMini tfmP;
    
    int lastVal = -1;

#ifndef DUE
#ifndef ESP32
    // Software serial pins
    int txPin = -1;
    int rxPin = -1;
#endif
#endif
public:
    Lidar();
    ~Lidar() {};

#ifndef DUE
#ifndef ESP32
    void Init(int txPin, int rxPin);
#endif
#endif
    void Init(HardwareSerial &serial);
    int ReadDistance();
};
#endif