#ifndef DEVICE_DRIVERS_I2C_H
#define DEVICE_DRIVERS_I2C_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>

typedef enum {
    I2C_PB6_PB7 = 0U,
    I2C_PB8_PB9,
    I2C_PB10_PB11
} I2C_CH_TypeDef;

void i2c_init(I2C_CH_TypeDef channel);
uint8_t i2c_check_address(I2C_CH_TypeDef channel, uint8_t address);
void i2c1_scan_bus(void);

#endif // DEVICE_DRIVERS_I2C_H