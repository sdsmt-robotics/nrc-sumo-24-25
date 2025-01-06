#include "Arduino.h"

#ifndef __AUTONOMY__
#define __AUTONOMY__

// Defines and config
#define START_DELAY_MS 5000
#define MAX_LIDAR_DETECTION_RANGE 244 // Note 244 (cm) => ~ 8 ft => arena size
#define LINE_DETECTION_THRESHOLD 500 // Note range is from 0 to (1024?)


enum State
{
    START,
    SEARCH,
    LINE_AVOID,
    ATTACK,
    DEFEND
};


class Autonomy
{
private:
    State state = START;
    State lastState = START;

    void start();
    void search();
    void lineAvoid();
    void attack();
    void defend();
public:
    Autonomy();
    ~Autonomy() {};

    void Init();

    void Loop();
};

#endif