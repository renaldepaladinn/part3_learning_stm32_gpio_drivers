#ifndef DEVICE_DRIVERS_I2C_H
#define DEVICE_DRIVERS_I2C_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>

void i2c_init(void);
uint8_t i2c_check_address(uint8_t address);

#endif // DEVICE_DRIVERS_I2C_H