#include <device_drivers/interrupts.h>
#include <device_drivers/ssd1306.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/system_configuration.h>
#include <device_drivers/i2c.h>
#include <device_drivers/usart.h>
#include <stdint.h>

int main (void) {    
    clocks_64MHz_init();
    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    jtag_disable();

    gpio_init(GPIOA, GPIO_PIN_0, INPUT_PULL_UP_DOWN, GPIO_PULL_DOWN);
    gpio_init(GPIOA, GPIO_PIN_6, OUTPUT_10MHZ_GENERAL_PUSH_PULL, GPIO_NO_PULL);
    gpio_init(GPIOA, GPIO_PIN_7, OUTPUT_10MHZ_GENERAL_PUSH_PULL, GPIO_NO_PULL);

    gpio_write(GPIOA, GPIO_PIN_6, GPIO_LOW);
    gpio_write(GPIOA, GPIO_PIN_7, GPIO_HIGH);

    exti_init(GPIO_A, GPIO_PIN_0, RISE_TRIG);
    while (1) {
        __WFI();
    }
 
}