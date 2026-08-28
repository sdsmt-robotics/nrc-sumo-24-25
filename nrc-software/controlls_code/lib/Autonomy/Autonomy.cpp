#include "Autonomy.h"

int lidarLessThanDist(Lidar &lidar, double distance)  
{
    int dist = lidar.ReadDistance();
    if (dist < 0)
    {
        return 0;
    }
    return dist < distance ? dist : 0;
}

int averageLessThanDist(Average<AVERAGE_SIZE> &average, double distance)
{
    int dist = average.GetAvg();
    if (dist < 0)
    {
        return 0;
    }
    return dist < distance ? dist : 0;
}


int Autonomy::lidarGetsPing(Corner corner)
{
    if (useAverage)
    {
        switch (corner)
        {
        case FL:
            return averageLessThanDist(*frontLeftLidarA, frontLidarRange);
        case FR:
            return averageLessThanDist(*frontRightLidarA, frontLidarRange);
        case BL:
            return averageLessThanDist(*backLeftLidarA, backLidarRange);
        case BR:
            return averageLessThanDist(*backRightLidarA, backLidarRange);
        }
    }
    else
    {
        switch (corner)
        {
        case FL:
            return lidarLessThanDist(*frontLeftLidar, frontLidarRange);
        case FR:
            return lidarLessThanDist(*frontRightLidar, frontLidarRange);
        case BL:
            return lidarLessThanDist(*backLeftLidar, backLidarRange);
        case BR:
            return lidarLessThanDist(*backRightLidar, backLidarRange);
        }
    }
}


#define LO localization->omega
#define LX localization->x
#define LY localization->y
#define F8 FOOT*8
void Autonomy::setLidarMaxRanges()
{
    if (LO < 90)
    {
        frontLidarRange = min((F8-LY)/cos(LO), (LX)/sin(LO));
        backLidarRange  = min((LY)/cos(LO), (F8-LX)/sin(LO));
    }
    else if (LO < 180)
    {
        frontLidarRange = min((LX)/cos(LO-90), (F8-LY)/sin(LO-90));
        backLidarRange  = min((F8-LX)/cos(LO-90), (LY)/sin(LO-90));
    }
    else if (LO < 270)
    {
        frontLidarRange = min((LY)/cos(LO-180), (F8-LX)/sin(LO-180));
        backLidarRange  = min((F8-LY)/cos(LO-180), (LX)/sin(LO-180));
    }
    else
    {
        frontLidarRange = min((F8-LX)/cos(LO-270), (LY)/sin(LO-270));
        backLidarRange  = min((LX)/cos(LO-270), (F8-LY)/sin(LO-270));
    }
    
}

Autonomy::Autonomy()
{
}

void Autonomy::Init(Lidar *frontLeftLidar, Lidar *frontRightLidar, Lidar *backLeftLidar, Lidar *backRightLidar,
              ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor,
              MotorControl *motorController, Localization *localization)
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
    
    this->motorController = motorController;

    this->localization = localization;
    pinMode(53, INPUT); // estop
    pinMode(51, OUTPUT); // onboard LEDs
    pinMode(33, OUTPUT);
    startMilis = millis();
}

void Autonomy::Init(Average<AVERAGE_SIZE> *frontLeftLidar, Average<AVERAGE_SIZE> *frontRightLidar, Average<AVERAGE_SIZE> *backLeftLidar, Average<AVERAGE_SIZE> *backRightLidar, 
                    ColorSensor *frontLeftColor, ColorSensor *frontRightColor, ColorSensor *backLeftColor, ColorSensor *backRightColor, 
                    MotorControl *motorController, Localization *localization)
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

    this->motorController = motorController;

    this->localization = localization;
}

void Autonomy::Loop()
{
    if (lastState != state)
    {
        Serial.print("Autonomy state: ");
        Serial.println(state);
        lastState = state;
    }

    if(!digitalRead(53)){
        state = START;
        startMilis = millis();
        motorController->StopAll();
    }
    else{
        switch (state)
        {
        case START:
            start();
            break;

        case SEARCH:
            search();
            break;

        case LINE_AVOID:
            // lineAvoid();
            search();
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
    long long int elapsedMilis = millis() - startMilis;

    static bool said4 = false;
    static bool said3 = false;
    static bool said2 = false;
    static bool said1 = false;

    if(elapsedMilis < 2){
        said4 = false;
        said3 = false;
        said2 = false;
        said1 = false;
        
    }
    if (elapsedMilis > 1000 && !said4)
    {
        Serial.println("4");
        said4 = true;
        digitalWrite(33, HIGH);
        digitalWrite(51, LOW);
    }
    if (elapsedMilis > 2000 && !said3)
    {
        Serial.println("3");
        said3 = true;
        digitalWrite(33, LOW);
        digitalWrite(51, HIGH);
    }
    if (elapsedMilis > 3000 && !said2)
    {
        Serial.println("2");
        said2 = true;
        digitalWrite(33, HIGH);
        digitalWrite(51, HIGH);
    }
    if (elapsedMilis > 4000 && !said1)
    {
        Serial.println("1");
        said1 = true;
        digitalWrite(33, LOW);
        digitalWrite(51, HIGH);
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

    // setLidarMaxRanges();
    bool flTrip = lidarGetsPing(FL);
    bool frTrip = lidarGetsPing(FR);
    bool brTrip = lidarGetsPing(BR);
    bool blTrip = lidarGetsPing(BL);

    bool colorSensorDetects = frontRightColor->GetDigital() || frontLeftColor->GetDigital() || 
                              backRightColor->GetDigital(); // || backLeftColor->GetDigital();
    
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
        setMotorsWithCooldown(-90, motorSpeed);
    }
    else if (lastSide == RIGHT)
    {
        setMotorsWithCooldown(90, motorSpeed);
    }
    else
    {
        setMotorsWithCooldown(0, 0);
    }
    
    
    // Change state logic
    // if (colorSensorDetects)
    // {
    //     state = LINE_AVOID;
    // }
    // else 
    if (activeSide != NONE)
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
    bool bl = false; //backLeftColor->GetDigital();
    
    if (fr||fl)
    {
        Serial.println("Front Color");
        setMotorsWithCooldown(0, -motorSpeed);
    }
    if (br||bl)
    {
        Serial.println("Back Color");
        setMotorsWithCooldown(0, motorSpeed);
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
    // setLidarMaxRanges();
    int flTrip = lidarGetsPing(FL);
    int frTrip = lidarGetsPing(FR);
    int blTrip = lidarGetsPing(BL);
    int brTrip = lidarGetsPing(BR);

    
    bool colorSensorDetects = frontRightColor->GetDigital() || frontLeftColor->GetDigital() || 
                              backRightColor->GetDigital(); // || backLeftColor->GetDigital();
    

    // if (colorSensorDetects)
    // {
    //     state = LINE_AVOID;
    // }
    // If robot directly in front or back
    // else 
    if (flTrip && frTrip)
    {
        activeSide = FRONT;
        setMotorsWithCooldown(180, motorSpeed);
        Serial.println("front trip");
    }
    else if (blTrip && brTrip)
    {
        activeSide = BACK;
        setMotorsWithCooldown(0, motorSpeed);
        Serial.println("back trip");
    }
    else if (blTrip || brTrip || frTrip || flTrip) {

        if (frTrip)
        {   
            activeSide = FRONT;
            Serial.println("Front Right Tripped");
            lastSide = RIGHT;
        }
        else if (flTrip)
        {
            activeSide = FRONT;
            Serial.println("Front Left Tripped");
            lastSide = LEFT;
        }
        else if (blTrip)
        {
            activeSide = BACK;
            // Flipped since other side
            Serial.println("Back Left Tripped");
            lastSide = RIGHT;
        }
        else if (brTrip)
        {
            activeSide = BACK;
            // Flipped since other side
            Serial.println("Back Right Tripped");
            lastSide = LEFT;
        }

        int distanceToBot = max(max(blTrip, brTrip), max(flTrip, frTrip));
        float omega = 0;

        // if (distanceToBot > MAX_LIDAR_DETECTION_RANGE) omega = 5;
        // else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/2) omega = 10;
        // else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/4) omega = 22.5;
        // else if (distanceToBot > MAX_LIDAR_DETECTION_RANGE/8) omega = 45;
        // else omega = 90;

        omega = 90;

        // Flip depending on left/right
        omega = (flTrip || brTrip) ? omega : -omega;
        // Add 180 depending on front back
        omega = (activeSide == BACK) ? omega  : omega+ 180;
        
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
