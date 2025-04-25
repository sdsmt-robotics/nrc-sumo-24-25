#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <Arduino.h>
#include <DabbleESP32.h> // https://github.com/STEMpedia/DabbleESP32

#define ENABLE_PIN 26 // 5
#define DRIVE_FORWARD_PIN 27 // 6
#define DRIVE_BACKWARD_PIN 14 // 7
#define DRIVE_LEFT_PIN 12 // 8
#define DRIVE_RIGHT_PIN 13 // 9


bool enableRemote = false; // Enable remote control

void setup()
{
    Serial.begin(115200);
    Dabble.begin("Sumo Robot"); //change the name inside the quotes, this will appear in your Bluetooth menu

    Serial.println("Dabble Initailized!");
    
    pinMode(ENABLE_PIN, OUTPUT); // Enable pin for remote control
    pinMode(DRIVE_FORWARD_PIN, OUTPUT); // Drive forward pin for remote control
    pinMode(DRIVE_BACKWARD_PIN, OUTPUT); // Drive backward pin for remote control
    pinMode(DRIVE_LEFT_PIN, OUTPUT); // Drive left pin for remote control
    pinMode(DRIVE_RIGHT_PIN, OUTPUT); // Drive right pin for remote control

    Serial.println("Pins Initialized!");
}

void loop() {
    delay(100); // Delay to avoid flooding the serial monitor
    Dabble.processInput();

    bool forward = enableRemote && (GamePad.isUpPressed() || GamePad.gety_axis() > 2); // Check if the forward button is pressed or joystick is moved up
    bool backward = enableRemote && (GamePad.isDownPressed() || GamePad.gety_axis() < -2); // Check if the backward button is pressed or joystick is moved down
    bool left = enableRemote && (GamePad.isLeftPressed() || GamePad.getx_axis() < -2); // Check if the left button is pressed or joystick is moved left
    bool right = enableRemote && (GamePad.isRightPressed() || GamePad.getx_axis() > 2); // Check if the right button is pressed or joystick is moved right
    
    digitalWrite(ENABLE_PIN, enableRemote);
    digitalWrite(DRIVE_FORWARD_PIN, forward); // Drive forward
    digitalWrite(DRIVE_BACKWARD_PIN, backward); // Drive backward
    digitalWrite(DRIVE_LEFT_PIN, left); // Drive left
    digitalWrite(DRIVE_RIGHT_PIN, right); // Drive right

    if(GamePad.isSquarePressed())
    {
        enableRemote = true;
        Serial.println("Remote Control Enabled");
    }
    if (GamePad.isCrossPressed())
    {
        enableRemote = false;  
        Serial.println("Remote Control Disabled");
    }
}