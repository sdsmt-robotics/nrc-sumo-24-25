#ifndef __LIDAR_H__
#define __LIDAR_H__

#include <Arduino.h>

// TODO: Make this class
class Lidar
{
private:
    /* data */
public:
    Lidar();
    ~Lidar();

    void Init();
    int ReadDistance();
};

Lidar::Lidar()
{
}

Lidar::~Lidar()
{
}

inline void Lidar::Init()
{
}

inline int Lidar::ReadDistance()
{
    return 0;
}

#endif