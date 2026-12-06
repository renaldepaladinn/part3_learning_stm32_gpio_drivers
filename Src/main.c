#include "device_drivers/ssd1306.h"
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/clocks.h>
#include <device_drivers/i2c.h>
#include <stdint.h>

int main (void) {    
    clocks_64MHz_init();

    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    RCC -> APB1ENR |= 0x03U; // Enable Clock for TIM2 and TIM3
    AFIO -> MAPR &= 0xF8FFFFFF; // Disable JTAG and enable SWD
    AFIO -> MAPR |= 0x02000000; // Disable JTAG and enable SWD

    gpio_init(GPIOB, GPIO_PIN_6, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL);
    gpio_init(GPIOB, GPIO_PIN_7, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL);

    i2c_init(I2C_PB6_PB7);

    delay_init();

    ssd1306_init(I2C_PB6_PB7, 0x3C);
    
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0x21);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 127);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0x22);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 7);

    for (uint16_t i = 0; i < 1024; i++) {
        i2c_ssd1306_write(I2C_PB6_PB7, 0x3C, 0x40, 0x00);
    }
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0x21);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 127);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0x22);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 0);
    ssd1306_cmd(I2C_PB6_PB7, 0x3C, 7);
    ssd1306_data(I2C_PB6_PB7, 0x3C, 0xFF);
    ssd1306_data(I2C_PB6_PB7, 0x3C, 0xFF);
    ssd1306_data(I2C_PB6_PB7, 0x3C, 0xFF);
    ssd1306_data(I2C_PB6_PB7, 0x3C, 0xFF);
    ssd1306_data(I2C_PB6_PB7, 0x3C, 0xFF);
    
}