//////////////////////////////////////////////////////////////////////////////
//Description: Example basic control code using a MCP2515 CAN Bus Interface module. This code uses
//             the CAN_BUS_SHIELD library found here:
//             https://github.com/Seeed-Studio/CAN_BUS_Shield
//             The motor controller must have the most recent firmware and be set to
//             some non-zero ID number.
//
// Motor is controlled by the following commands over serial:
//    - ' ' = STOP
//    - 'r X.YY' = Set percent output to value in [-1.0, 1.0].
//
/////////////////////////////////////////////////////////////////////////////

#include <Arduino.h>
#include <SPI.h>
#include "SparkMax.h"
#include "TalonSrx.h"

#define MTR_CAN_ID 1 // ID of the motor controller we are communicating with

// The motor we are controlling
//! Uncomment the motor type with which you are interfacing.
SparkMax motor(MTR_CAN_ID);
SparkMax motor2(4);
//TalonSrx motor(MTR_CAN_ID);

//============SPI CAN Module============
// #include <mcp_can.h>

// #include "can-serial.h"
// #include "mcp2515_can.h"
// #include "mcp_can.h"
#include <Serial_CAN_Module.h>
#include <HardwareSerial.h>

#define can_tx 2
#define can_rx 3


Serial_CAN can;

// CAN Bus pins
#ifdef ESP32
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 5
#else
    #include <SoftwareSerial.h>
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 10
#endif

// SPIClass canSPI(VSPI);
float val = 0;
bool up = true;

// Initialization function for the CAN module.
bool canInit() {
    // Serial2.begin(9600);
    #ifdef ESP32
        can.begin(Serial2, 115200);
    #else
        can.begin(2,3,9600);
    #endif
    return true;
}

// Sending function for the CAN module
void canSend(unsigned long id, uint8_t ext, uint8_t rtrBit, uint8_t len, const uint8_t *dat) {
    can.send(id, ext, 0, len, dat);
}

// Receiving function for the CAN module
unsigned canReceive(uint32_t *id, uint8_t *dat) {
    byte len = 0;
    // CAN.readMsgBuf(&len, dat);
    // *id = CAN.getCanId();
    return len;
}

//=====setup================================================================
void CAN_setup() {
    Serial.begin(115200);
    Serial.setTimeout(5000);
    while (!Serial)
        ;  // wait for Serial

    Serial.println("initializing...");
    Serial.flush();
    
    //set the baudrate and let it know we are using the 8MHz oscilator on the CAN module
    if (!canInit()) {
        Serial.println("Failed to init CAN!");
        while (!canInit()) {
            Serial.println("Failed to init CAN!");
        }
    }
    Serial.println("CAN BUS Shield Init OK!");

    // Add the sender for the CAN communications.
    Serial.println("Adding CAN sender...");
    FrcMotorController::addCanSender(canSend);

    // Clear faults    
    Serial.println("Clearing faults...");
    motor.clearFaults();
    motor2.clearFaults();

    Serial.println("Starting main loop.");
}

//=====loop================================================================
void CAN_loop() {
    static bool running = true;
    // Update at a fixed interval (<100ms I think)
    delay(50);
    FrcMotorController::sendKeepAlive();
    
    if((val < 0.25) && up)
        val+= 0.005;
    else if((val > -0.25) && !up)
        val-= 0.005;
    else
        up = !up;

    // Note on some weirdness: CTR motor controllers must be continuously sent the value for it to keep running. This is *not* the case on the Spark Max. So the below code is not needed in that case. 
    static unsigned long lastSend = millis();
    if (running && millis() - lastSend > 50) {
        motor.setPower(val);
        motor2.setPower(val);
        Serial.print("set power: ");
        Serial.println(val);
        lastSend = millis();
    }
}
