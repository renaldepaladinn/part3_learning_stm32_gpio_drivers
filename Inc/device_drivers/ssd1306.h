#ifndef DEVICE_DRIVERS_SSD1306_H
#define DEVICE_DRIVERS_SSD1306_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/i2c.h>

#define SSD1306_CMD 0x00
#define SSD1306_DATA 0x40

extern uint8_t ssd1306_buffer[128 * 8];

void ssd1306_init(I2C_CH_TypeDef channel, uint8_t address);
void ssd1306_cmd(I2C_CH_TypeDef channel, uint8_t address, uint8_t cmd);
void ssd1306_data(I2C_CH_TypeDef channel, uint8_t address, uint8_t data);
void i2c_ssd1306_write(I2C_CH_TypeDef channel, uint8_t address, uint8_t control_byte, uint8_t data);
void ssd1306_clear(I2C_CH_TypeDef channel, uint8_t address);
void ssd1306_clear_buffer(void);
void ssd1306_update(I2C_CH_TypeDef channel, uint8_t address);
void ssd1306_draw_pixel(int x, int y);

#endif // DEVICE_DRIVERS_SSD1306_H