#include "TankDrive.h"
#include "MotorControl.h"

class KeyboardController
{
private:
    TankDrive motors(int);//4);
public:
    KeyboardController();
    ~KeyboardController() {}

    void Init();
    void Loop();
};

KeyboardController::KeyboardController()
{
    motors(4);
    //this->motorController = motorController;
}

inline void KeyboardController::Init()
{
}

inline void KeyboardController::Loop()
{
    if (Serial.available())
    {
        byte incomingByte = Serial.read();
        
        Serial.print(" I received:");

        Serial.println(incomingByte);
    }
    
}
