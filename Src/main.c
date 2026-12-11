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

    gpio_init(GPIOA, GPIO_PIN_6, OUTPUT_10MHZ_GENERAL_PUSH_PULL, GPIO_NO_PULL);

    delay_init();

    usart_init(USART1_PA9_PA10, 9600);

    while (1) {
        char temp = usart_receive(USART1_PA9_PA10);
        usart_print(USART1_PA9_PA10, "Received: ");
        usart_send(USART1_PA9_PA10, temp);
        usart_print(USART1_PA9_PA10, "\r\n");
        if (temp == 'h') {
            gpio_write(GPIOA, GPIO_PIN_6, GPIO_HIGH);
        } else if (temp == 'l') {
            gpio_write(GPIOA, GPIO_PIN_6, GPIO_LOW);
        }
    }
 
}