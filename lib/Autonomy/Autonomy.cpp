#include "Autonomy.h"

bool lidarGetsPing(Lidar *lidar)
{
    return lidar->ReadDistance() < MAX_LIDAR_DETECTION_RANGE;
}

Autonomy::Autonomy()
{
}

void Autonomy::Init(Lidar *frontLeftLidar, Lidar *frontRightLidar, Lidar *backLeftLidar, Lidar *backRightLidar,
              ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor,
              MotorControl *motorController)
{
    // Inject sensors
    this->frontLeftLidar = frontLeftLidar;
    this->frontRightLidar = frontRightLidar;
    this->backLeftLidar = backLeftLidar;
    this->backRightLidar = backRightLidar;

    this->frontLeftColor = frontLeftColor;
    this->frontRightColor = frontRightColor;
    this->backLeftColor = backLeftColor;
    this->backRightColor = backRightColor; 

    this->motorController = motorController;

    Serial.println("Autonomy Init");
}

void Autonomy::Loop()
{
    Serial.print("Autonomy state: ");
    Serial.println(state);

    switch (state)
    {
    case START:
        start();
        break;

    case SEARCH:
        search();
        break;

    case LINE_AVOID:
        lineAvoid();
        break;

    case ATTACK:
        attack();
        break;

    case DEFEND:
        defend();
        break;

    default:
        break;
    }
}

void Autonomy::start()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        // Left for consistency probably wont need this
        switch (lastState)
        {
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)
    // TODO MTK: What needs to be done at start?
    // For now I just move directly to search after a delay
    static int startMilis = millis();
    int elapsedMilis = millis() - startMilis;

    // Change state logic
    if (elapsedMilis > START_DELAY_MS)
    {
        state = SEARCH;
    }
}

void Autonomy::search()
{   
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    
    // State logic (always run)
    activeSide = NONE;

    bool flTrip = lidarGetsPing(frontLeftLidar);
    bool frTrip = lidarGetsPing(frontRightLidar);
    bool blTrip = lidarGetsPing(backLeftLidar);
    bool brTrip = lidarGetsPing(backRightLidar);
    
    if (flTrip || frTrip)
    {
        activeSide = FRONT;

        if (frTrip && flTrip)
        {
            lastSide = NONE;
        }
        else if (frTrip)
        {
            lastSide = RIGHT;
        }
        else if (flTrip)
        {
            lastSide = LEFT;
        }
        
    }
    else if (blTrip || brTrip)
    {
        activeSide = BACK;

        if (brTrip && blTrip)
        {
            lastSide = NONE;
        }
        else if (blTrip)
        {
            // Flipped since other side
            lastSide = RIGHT;
        }
        else if (brTrip)
        {
            // Flipped since other side
            lastSide = LEFT;
        }
    }
    
    // Drive robot in appropriate direction
    if (lastSide == LEFT)
    {
        motorController->SetMotors(90, 0.1, 0);
    }
    else if (lastSide == RIGHT)
    {
        motorController->SetMotors(-90, 0.1, 0);
    }
    else
    {
        motorController->StopAll();
    }
    
    
    // Change state logic
    if (lastSide == NONE && activeSide != NONE)
    {
        state = ATTACK;
    }
    else if (false) // TODO MTK - Impliment logic for switching to this mode
    {
        state = LINE_AVOID;
    }
}

void Autonomy::lineAvoid()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case ATTACK:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = ATTACK;
    }
    else if (false)
    {
        state = LINE_AVOID;
    }
}

void Autonomy::attack()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case DEFEND:
            break;
        default:
            break;
        }
    }

    // State logic (always run)
    bool flTrip = lidarGetsPing(frontLeftLidar);
    bool frTrip = lidarGetsPing(frontRightLidar);
    bool blTrip = lidarGetsPing(backLeftLidar);
    bool brTrip = lidarGetsPing(backRightLidar);

    if (activeSide == FRONT)
    {
        motorController->SetMotors(0, 0.1, 0);
    }
    else if (activeSide == BACK)
    {
        motorController->SetMotors(180, 0.1, 0);
    }

    // Change state logic
    if (false)
    {
        state = DEFEND;
    }
    else if (!((blTrip && brTrip) || (frTrip && flTrip)))
    {
        activeSide = NONE;
        state = SEARCH;
    }
}

void Autonomy::defend()
{
    // Start of state logic (run on change)
    if (lastState != state)
    {
        switch (lastState)
        {
        case START:
            break;
        case SEARCH:
            break;
        case LINE_AVOID:
            break;
        case ATTACK:
            break;
        default:
            break;
        }
    }

    // State logic (always run)

    // Change state logic
    if (false)
    {
        state = SEARCH;
    }
}