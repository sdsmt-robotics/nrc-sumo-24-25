#ifndef __LIDAR_H__
#define __LIDAR_H__

#include <Arduino.h>

// TODO: Make this class
class Lidar
{
private:   
    // Initialize variables
    int16_t tfDist = 0;    // Distance to object in centimeters
    int16_t tfFlux = 0;    // Strength or quality of return signal
    int16_t tfTemp = 0;    // Internal temperature of Lidar sensor chip

    // Software serial pins
    int txPin = -1;
    int rxPin = -1;
public:
    Lidar(int txPin, int rxPin);
    ~Lidar() {};

    void Init();
    int ReadDistance();
};
#endif