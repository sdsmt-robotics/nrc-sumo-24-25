#ifndef __IMU_H__
#define __IMU_H__
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

struct XYZ
{
    float x = 0;
    float y = 0;
    float z = 0;

    XYZ(int x, int y, int z): x(x), y(y), z(z) {}
};



class IMU
{
private:
    sensors_event_t imu_event;
    Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire);
public:
    IMU(/* args */);
    ~IMU() {};

    void Init();

    XYZ GetAcceleration();
    XYZ GetOrientation();
};
#endif