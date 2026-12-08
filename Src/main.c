#include <device_drivers/ssd1306.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/system_configuration.h>
#include <device_drivers/i2c.h>
#include <stdint.h>

int main (void) {    
    clocks_64MHz_init();
    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    jtag_disable();

    gpio_init(GPIOB, GPIO_PIN_6, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL);
    gpio_init(GPIOB, GPIO_PIN_7, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL);

    i2c_init(I2C_PB6_PB7);

    delay_init();

    ssd1306_init(I2C_PB6_PB7, 0x3C);
    
    ssd1306_clear(I2C_PB6_PB7, 0x3C);
    
    ssd1306_clear_buffer();

    ssd1306_draw_pixel(63, 31);
    ssd1306_draw_pixel(64, 32);
    ssd1306_draw_pixel(0, 0);
    ssd1306_draw_pixel(1, 1);
    ssd1306_update(I2C_PB6_PB7, 0x3C);
}