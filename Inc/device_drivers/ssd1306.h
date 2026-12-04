#ifndef DEVICE_DRIVERS_SSD1306_H
#define DEVICE_DRIVERS_SSD1306_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>

void ssd1306_init(void);
void ssd1306_cmd(uint8_t cmd);
void i2c_ssd1306_write(uint8_t address, uint8_t control_byte, uint8_t data);

#endif // DEVICE_DRIVERS_SSD1306_H