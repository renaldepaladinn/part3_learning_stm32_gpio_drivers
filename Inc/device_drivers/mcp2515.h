#ifndef DEVICE_DRIVERS_MCP2515_H
#define DEVICE_DRIVERS_MCP2515_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/spi.h>

void mcp2515_reset(void);
uint8_t mcp2515_read(uint8_t address);
void mcp2515_write(uint8_t address, uint8_t data);

#endif // DEVICE_DRIVERS_MCP2515_H