#ifndef __LIDAR_H__
#define __LIDAR_H__

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <TFMPlus.h>

// TODO: Make this class
class Lidar
{
private:   
    // Initialize variables
    int16_t tfDist = 0;    // Distance to object in centimeters
    int16_t tfFlux = 0;    // Strength or quality of return signal
    int16_t tfTemp = 0;    // Internal temperature of Lidar sensor chip
    
    TFMPlus tfmP;
    
    int lastVal = -1;

    // Software serial pins
    int txPin = -1;
    int rxPin = -1;
public:
    Lidar();
    ~Lidar() {};

    void Init(int txPin, int rxPin);
    void Init(HardwareSerial &serial);
    int ReadDistance();
};
#endif