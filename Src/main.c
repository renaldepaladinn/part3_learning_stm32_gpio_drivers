#include <device_drivers/mcp2515.h>
#include <device_drivers/spi.h>
#include <device_drivers/interrupts.h>
#include <device_drivers/ssd1306.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/system_configuration.h>
#include <device_drivers/i2c.h>
#include <device_drivers/usart.h>
#include <device_drivers/adc.h>
#include <stdint.h>

int main (void) {    
    clocks_64MHz_init();
    RCC-> APB2ENR |= RCC_APB2ENR_AFIOEN |  RCC_APB2ENR_IOPAEN |  RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN;               
    //CS
    gpio_init(GPIOA, GPIO_PIN_4, OUTPUT_10MHZ_GENERAL_PUSH_PULL, GPIO_PULL_UP);
    //CLK
    gpio_init(GPIOA, GPIO_PIN_5, OUTPUT_10MHZ_AF_PUSH_PULL, GPIO_NO_PULL);
    //MISO
    gpio_init(GPIOA, GPIO_PIN_6, INPUT_FLOATING, GPIO_NO_PULL);
    //MOSI
    gpio_init(GPIOA, GPIO_PIN_7, OUTPUT_10MHZ_AF_PUSH_PULL  , GPIO_NO_PULL);
    jtag_disable();
    delay_init();
    spi_init(SPI_1);
    while (1) {
        mcp2515_reset();
        delay_ms(10);
        uint8_t canstat = mcp2515_read(0x0E);
 
        

    }
}