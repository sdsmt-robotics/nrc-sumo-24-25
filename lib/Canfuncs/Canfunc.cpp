#include "Canfunc.h"

// Initialization function for the CAN module.
bool canInit() {
    //! Note: The CAN MCP2515 CAN module must be using a 16MHz oscilator or THIS WILL NOT WORK!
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
