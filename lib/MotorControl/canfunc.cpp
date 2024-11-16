#include "canFuncs.h"
#include <SPI.h>
#include "globals.h"

mcp2515_can CAN(CAN_CS_PIN);  // Set CS pin

bool canInit(SPIClass *_spi) {
    CAN.setSPI(_spi);

    if (CAN.begin(CAN_1000KBPS, MCP_16MHz) != CAN_OK) { //! Make sure oscilator set to correct value!!!
        return false;
    }

    return true;
}

void canSend(unsigned long id, uint8_t ext, uint8_t rtrBit, uint8_t len, const uint8_t *dat) {
    // sendMsgBuf(unsigned long id, byte ext, byte len, const byte *buf)
    CAN.sendMsgBuf(id, ext, 0, len, dat, true);
}

unsigned canReceive(uint32_t *id, uint8_t *dat) {
    byte len = 0;
    CAN.readMsgBuf(&len, dat);
    *id = CAN.getCanId();
    return len;
}