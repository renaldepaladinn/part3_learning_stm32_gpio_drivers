#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/clocks.h>
#include <device_drivers/i2c.h>
#include <stdint.h>

volatile uint8_t TARGET_ADDR = 0x3C;
volatile uint32_t ACK_NUM;
volatile uint32_t NACK_NUM;

int main (void) {    
    clocks_64MHz_init();

    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    RCC -> APB1ENR |= 0x03U; // Enable Clock for TIM2 and TIM3
    AFIO -> MAPR &= 0xF8FFFFFF; // Disable JTAG and enable SWD
    AFIO -> MAPR |= 0x02000000; // Disable JTAG and enable SWD

    i2c_init(I2C_PB6_PB7);

    delay_init();
    
    while (1) {
        volatile uint8_t ack = i2c_check_address(I2C_PB6_PB7, TARGET_ADDR);
        if (ack) {
            ACK_NUM++;
        } else {
            NACK_NUM++;
        }
        delay_ms(100);
    }
}