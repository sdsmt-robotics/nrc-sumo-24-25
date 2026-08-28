#include <Arduino.h>
#include "Lidar.h"
#include "ColorSensor.h"
#include "MotorControl.h"
#include "Average.h"
#include "IMU.h"
#include "Localization.h"

#ifndef __AUTONOMY_H__
#define __AUTONOMY_H__

// Defines and config
#define START_DELAY_MS 5000
#define MAX_LIDAR_DETECTION_RANGE 70 // Note 244 (cm) => ~ 8 ft => arena size
#define LINE_DETECTION_THRESHOLD 400 // Note range is from 0 to (1024)
#define MOTOR_UPDATE_INTERVAL 150
#define AVERAGE_SIZE 30

enum State
{
    START,
    SEARCH,
    LINE_AVOID,
    ATTACK,
    DEFEND
};

enum Side 
{
    NONE,
    FRONT,
    BACK,
    LEFT,
    RIGHT
};

enum Corner
{
    FR,
    FL,
    BR,
    BL
};

class Autonomy
{
private:
    State state = START;
    State lastState = START;

    Side activeSide = NONE;
    Side lastSide = LEFT;

    Lidar *frontLeftLidar; 
    Lidar *frontRightLidar;
    Lidar *backLeftLidar; 
    Lidar *backRightLidar; 

    bool useAverage = false;
    Average<AVERAGE_SIZE> *frontLeftLidarA; 
    Average<AVERAGE_SIZE> *frontRightLidarA;
    Average<AVERAGE_SIZE> *backLeftLidarA; 
    Average<AVERAGE_SIZE> *backRightLidarA;    
              
    ColorSensor *frontLeftColor; 
    ColorSensor *frontRightColor;
    ColorSensor *backLeftColor;
    ColorSensor *backRightColor;

    MotorControl *motorController;
    float motorSpeed = 0.15;

    Localization *localization;

    void start();
    void search();
    void lineAvoid();
    void attack();
    void defend();
    void setMotorsWithCooldown(float omega, float vel, float yvel = 0);
    int lidarGetsPing(Corner corner);
    void setLidarMaxRanges();
    long long int startMilis;

    double backLidarRange = 2.5*FOOT;
    double frontLidarRange = 2.5*FOOT;
public:
    Autonomy();
    ~Autonomy() {};

    void Init(Lidar *frontLeftLidar, Lidar *frontRightLidar, Lidar *backLeftLidar, Lidar *backRightLidar,
              ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor,
              MotorControl *motorController, Localization *localization);

    void Init(Average<AVERAGE_SIZE> *frontLeftLidar, Average<AVERAGE_SIZE> *frontRightLidar, Average<AVERAGE_SIZE> *backLeftLidar, Average<AVERAGE_SIZE> *backRightLidar,
              ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor,
              MotorControl *motorController, Localization *localization);

    void Loop();
};

#endif