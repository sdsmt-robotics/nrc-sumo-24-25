#include "Autonomy.h"

int lidarLessThanDist(Lidar &lidar)  
{
    int dist = lidar.ReadDistance();
    if (dist < 0)
    {
        return 0;
    }
    return (dist < MAX_LIDAR_DETECTION_RANGE) ? dist : 0;
}

int averageLessThanDist(Average<AVERAGE_SIZE> &average)
{
    int dist = average.GetAvg();
    if (dist < 0)
    {
        return 0;
    }
    return (dist < MAX_LIDAR_DETECTION_RANGE) ? dist : 0;
}


int Autonomy::lidarGetsPing(Corner corner)
{
    if (useAverage)
    {
        switch (corner)
        {
        case FL:
            return averageLessThanDist(*frontLeftLidarA);
        case FR:
            return averageLessThanDist(*frontRightLidarA);
        case BL:
            return averageLessThanDist(*backLeftLidarA);
        case BR:
            return averageLessThanDist(*backRightLidarA);
        }
    }
    else
    {
        switch (corner)
        {
        case FL:
            return lidarLessThanDist(*frontLeftLidar);
        case FR:
            return lidarLessThanDist(*frontRightLidar);
        case BL:
            return lidarLessThanDist(*backLeftLidar);
        case BR:
            return lidarLessThanDist(*backRightLidar);
        }
    }
}

Autonomy::Autonomy()
{
}

void Autonomy::Init(Lidar *frontLeftLidar, Lidar *frontRightLidar, Lidar *backLeftLidar, Lidar *backRightLidar,
              ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor,
              IMU *imu, MotorControl *motorController)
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

    this->frontLeftColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->frontRightColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->backLeftColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->backRightColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    
    this->imu = imu;

    this->motorController = motorController;
}

void Autonomy::Init(Average<AVERAGE_SIZE> *frontLeftLidar, Average<AVERAGE_SIZE> *frontRightLidar, Average<AVERAGE_SIZE> *backLeftLidar, Average<AVERAGE_SIZE> *backRightLidar, 
                    ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, 
                    IMU *imu, MotorControl *motorController)
{
    // Inject sensors
    useAverage = true;
    this->frontLeftLidarA = frontLeftLidar;
    this->frontRightLidarA = frontRightLidar;
    this->backLeftLidarA = backLeftLidar;
    this->backRightLidarA = backRightLidar;

    this->frontLeftColor = frontLeftColor;
    this->frontRightColor = frontRightColor;
    this->backLeftColor = backLeftColor;
    this->backRightColor = backRightColor; 

    this->frontLeftColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->frontRightColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->backLeftColor->SetSensitivity(LINE_DETECTION_THRESHOLD);
    this->backRightColor->SetSensitivity(LINE_DETECTION_THRESHOLD);

    this->imu = imu;

    this->motorController = motorController;
}

void Autonomy::Loop()
{
    if (lastState != state)
    {
        Serial.print("Autonomy state: ");
        Serial.println(state);
        lastState = state;
    }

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

    static bool said4 = false;
    static bool said3 = false;
    static bool said2 = false;
    static bool said1 = false;

    if (elapsedMilis > 1000 && !said4)
    {
        Serial.println("4");
        said4 = true;
    }
    if (elapsedMilis > 2000 && !said3)
    {
        Serial.println("3");
        said3 = true;
    }
    if (elapsedMilis > 3000 && !said2)
    {
        Serial.println("2");
        said2 = true;
    }
    if (elapsedMilis > 4000 && !said1)
    {
        Serial.println("1");
        said1 = true;
    }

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

    // TODO MTK: Lidar that gets checked first has wierd delay issues. Yay integration
    bool flTrip = lidarGetsPing(FL);
    bool frTrip = lidarGetsPing(FR);
    bool brTrip = lidarGetsPing(BR);
    bool blTrip = lidarGetsPing(BL);

    bool colorSensorDetects = frontRightColor->GetDigital() || frontLeftColor->GetDigital() || 
                              backRightColor->GetDigital() || backLeftColor->GetDigital();
    
    // TODO MTK: IF both lidars drop at the same time it stops motors???
    if (flTrip || frTrip)
    {
        activeSide = FRONT;

        if (frTrip && flTrip)
        {
            Serial.println("Front Tripped");
            lastSide = NONE;
        }
        else if (frTrip)
        {   
            Serial.println("Front Right Tripped");
            lastSide = RIGHT;
        }
        else if (flTrip)
        {
            Serial.println("Front Left Tripped");
            lastSide = LEFT;
        }
        
    }
    else if (blTrip || brTrip)
    {
        activeSide = BACK;

        if (brTrip && blTrip)
        {
            Serial.println("Back Tripped");
            lastSide = NONE;
        }
        else if (blTrip)
        {
            // Flipped since other side
            Serial.println("Back Left Tripped");
            lastSide = RIGHT;
        }
        else if (brTrip)
        {
            // Flipped since other side
            Serial.println("Back Right Tripped");
            lastSide = LEFT;
        }
    }
    
    // Drive robot in appropriate direction
    if (lastSide == LEFT)
    {
        setMotorsWithCooldown(-90, 0.1);
    }
    else if (lastSide == RIGHT)
    {
        setMotorsWithCooldown(90, 0.1);
    }
    else
    {
        setMotorsWithCooldown(0, 0);
    }
    
    
    // Change state logic
    if (colorSensorDetects)
    {
        state = LINE_AVOID;
    }
    else if (activeSide != NONE)
    {
        state = ATTACK;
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
    bool fr = frontRightColor->GetDigital();
    bool fl = frontLeftColor->GetDigital();
    bool br = backRightColor->GetDigital();
    bool bl = backLeftColor->GetDigital();
    
    if (fr||fl)
    {
        Serial.println("Front Color");
        setMotorsWithCooldown(0, -0.1);
    }
    if (br||bl)
    {
        Serial.println("Back Color");
        setMotorsWithCooldown(0, 0.1);
    }
    // setMotorsWithCooldown(0, 0);

    // TODO MTK: This should probably only switch back after driving some distance from the line?
    // TODO MTK: This probably has issues if pushed from the side into the line? Maybe not though bcs hex shape?
    // Change state logic
    if (!(fr||fl||br||bl))
    {
        state = SEARCH;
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
    int flTrip = lidarGetsPing(FL);
    int frTrip = lidarGetsPing(FR);
    int blTrip = lidarGetsPing(BL);
    int brTrip = lidarGetsPing(BR);

    // If robot directly in front or back
    if (flTrip && frTrip)
    {
        activeSide = FRONT;
        setMotorsWithCooldown(0, motorSpeed);
    }
    else if (blTrip && brTrip)
    {
        activeSide = BACK;
        setMotorsWithCooldown(180, motorSpeed);
    }
    else if (blTrip || brTrip || frTrip || flTrip) {

        if (frTrip)
        {   
            Serial.println("Front Right Tripped");
            lastSide = RIGHT;
        }
        else if (flTrip)
        {
            Serial.println("Front Left Tripped");
            lastSide = LEFT;
        }
        else if (blTrip)
        {
            // Flipped since other side
            Serial.println("Back Left Tripped");
            lastSide = RIGHT;
        }
        else if (brTrip)
        {
            // Flipped since other side
            Serial.println("Back Right Tripped");
            lastSide = LEFT;
        }

        int distanceToBot = max(max(blTrip, brTrip), max(flTrip, frTrip));
        float omega = 0;

        if (distanceToBot > MAX_LIDAR_DETECTION_RANGE) omega = 5;
        else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/2) omega = 10;
        else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/4) omega = 22.5;
        else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/8) omega = 45;
        else omega = 90;

        // Flip depending on left/right
        omega = (flTrip || brTrip) ? omega : -omega;
        // Add 180 depending on front back
        omega = (activeSide == BACK) ? omega + 180 : omega;
        
        setMotorsWithCooldown(omega, motorSpeed);
    }
    // Change state logic
    else
    {
        
        activeSide = NONE;
        state = SEARCH;
    }

    if (false)
    {
        state = DEFEND;
    }
    // else if (!(blTrip || brTrip || frTrip || flTrip))
    // {
    //     activeSide = NONE;
    //     state = SEARCH;
    // }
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

void Autonomy::setMotorsWithCooldown(float omega, float vel, float yvel)
{
    static long long int lastUpdate = millis();
    if (millis() - lastUpdate > MOTOR_UPDATE_INTERVAL)
    {
        motorController->SetMotors(omega, vel, 0);
    }
}
