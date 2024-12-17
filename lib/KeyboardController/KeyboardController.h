#include "TankDrive.h"
#include "MotorControl.h"

class KeyboardController
{
private:
    float vel = 0;
    float angle = 0;         

    TankDrive motors;
public:
    KeyboardController(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID);
    ~KeyboardController() {}

    void Init();
    void Loop();
};

KeyboardController::KeyboardController(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID) : motors(frontLeftCanID, frontRightCanID, backLeftCanID, backRightCanID)
{
}

inline void KeyboardController::Init()
{
    motors.Init();
}

inline void KeyboardController::Loop()
{
    static int last = millis();
    

    static unsigned long long lastMotorCommand = millis();
    if (Serial.available())
    {        
        byte incomingByte = Serial.read();
        
        // Serial.print(" I received:");
        // Serial.println(incomingByte);

        switch (incomingByte)
        {
        case 'a':
            angle += 1;
            break;
        case 's':
            vel -= 0.01;
            break;
        case 'd':
            angle -= 1;
            break;
        case 'w':
            vel += 0.01;
            break;
        case ' ':
            vel = 0;
            angle = 0;
            break;
        
        default:
            break;
        }
        lastMotorCommand = millis();
    }

    // if (millis() - lastMotorCommand > 500)
    // {
    //     if (vel > 0.05)
    //     {
    //         vel -= 0.05;
    //         /* code */
    //     }  
    //     else if (vel < -0.05)
    //     {
    //         vel += 0.05;
    //     }
    //     else 
    //     {
    //         vel = 0;
    //     }
        
    //     angle = 0;
    //     lastMotorCommand = millis();
    // }

    float actualAngle = vel < 0 ? angle + 180 : angle;
    float actualVel = (vel > 1) ? 1 : ((vel < -1) ? -1 : vel);
    actualVel = actualVel < 0 ? -actualVel : actualVel;  

    while (actualAngle < 0)
    {
        actualAngle += 360;
    }
    while (actualAngle > 360)
    {
        actualAngle -= 360;
    }
    
    if (vel )
    {
        /* code */
    }
    


    if (actualAngle > 0 && actualAngle <= 90)
    {
          
    }
    else if (actualAngle > 90 && actualAngle <= 180)
    {

    }
    else if (actualAngle > 180 && actualAngle <= 270)
    {

    }
    else
    {

    }
    

    
    motors.KeepAlive();
    if (millis() - last > 30)
    {

        motors.SetMotors(actualAngle, actualVel);
        Serial.print("Set motors: ");
        Serial.print(actualAngle);
        Serial.print(", ");
        Serial.println(actualVel);

        last = millis();
    }

}
