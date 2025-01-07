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
    static unsigned long long last = millis();
    
    if (Serial.available())
    {        
        byte incomingByte = Serial.read();
        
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
    }

    motors.KeepAlive();
    if (millis() - last > 30)
    {

        motors.SetMotors(angle, vel);
        Serial.print("Set motors: ");
        Serial.print(angle);
        Serial.print(", ");
        Serial.println(angle);

        last = millis();
    }
}
