/**
 * Helper functions for managing CAN initializing, sending, and receiving. 
 */

#ifndef _CAN_FUNCS_H_
#define _CAN_FUNCS_H_

#include "SparkMax.h"
#ifdef USE_SPI
#include <SPI.h>
#include <mcp_can.h>
#include <mcp2515_can.h>
#else
#include <Serial_CAN_Module.h>
#endif

bool canInit();
void canSend(unsigned long id, uint8_t ext, uint8_t rtrBit, uint8_t len, const uint8_t *dat);
unsigned canReceive(uint32_t *id, uint8_t *dat);

#endif