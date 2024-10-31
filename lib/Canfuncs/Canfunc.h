//============SPI CAN Module============
#ifndef CANFUNCS
#define CANFUNCS

#include <mcp_can.h>

#include "can-serial.h"
#include "mcp2515_can.h"
#include "mcp_can.h"

// CAN Bus pins
#ifdef ESP32
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 5
#else
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 8
#endif

mcp2515_can CAN(CAN_CS_PIN);
bool canInit();
void canSend(unsigned long id, uint8_t ext, uint8_t rtrBit, uint8_t len, const uint8_t *dat);
unsigned canReceive(uint32_t *id, uint8_t *dat);

#endif