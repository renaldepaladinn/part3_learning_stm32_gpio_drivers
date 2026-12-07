#ifndef DEVICE_DRIVERS_SSD1306_H
#define DEVICE_DRIVERS_SSD1306_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/i2c.h>

#define SSD1306_CMD 0x00
#define SSD1306_DATA 0x40

void ssd1306_init(I2C_CH_TypeDef channel_i2c, uint8_t address_i2c);
void ssd1306_cmd(I2C_CH_TypeDef channel_driver, uint8_t address_driver, uint8_t cmd_driver);
void ssd1306_data(I2C_CH_TypeDef channel_driver, uint8_t address_driver, uint8_t data_driver);
void i2c_ssd1306_write(I2C_CH_TypeDef channel, uint8_t address, uint8_t control_byte, uint8_t data);
void ssd1306_clear(void);

#endif // DEVICE_DRIVERS_SSD1306_H