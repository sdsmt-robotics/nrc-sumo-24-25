#include "canfunc.h"
#include "globals.h"

//SparkMax motor(MTR_CAN_ID);

#define can_tx 2
#define can_rx 3

#ifdef USE_SPI
mcp2515_can CAN(CAN_CS_PIN);


// Initialization function for the CAN module.
bool canInit() {
    return CAN.begin(CAN_1000KBPS, MCP_16MHz) == CAN_OK;
}

// Sending function for the CAN module
void canSend(unsigned long id, uint8_t ext, uint8_t rtrBit, uint8_t len, const uint8_t *dat) {
    CAN.sendMsgBuf(id, ext, len, dat);
}

// Receiving function for the CAN module
unsigned canReceive(uint32_t *id, uint8_t *dat) {
    byte len = 0;
    CAN.readMsgBuf(&len, dat);
    *id = CAN.getCanId();
    return len;
}

#else
Serial_CAN can; 


// Initialization function for the CAN module.
bool canInit() {
    // Serial2.begin(9600);
    #ifdef ESP32
        can.begin(Serial2, 115200);
    #else
        can.begin(can_tx,can_rx,9600);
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
#endif