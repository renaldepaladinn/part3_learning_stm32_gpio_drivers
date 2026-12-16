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
    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    jtag_disable();
    delay_init();
    adc_init();
    gpio_init(GPIOA, GPIO_PIN_0, INPUT_ANALOG, GPIO_NO_PULL);
    single_mode(GPIO_A, GPIO_PIN_0);
    while (1) {
        uint32_t value_adc = adc_read();
    }
 
}