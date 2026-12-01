#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>
#include <device_drivers/timers.h>
#include <device_drivers/utilities.h>
#include <device_drivers/clocks.h>
#include <stdint.h>

int main (void) {    
    clocks_64MHz_init();

    RCC -> APB2ENR |= 0x1D; // Enable Clock for AFIO and GPIOA, GPIOB, GPIOC
    RCC -> APB1ENR |= 0x03U; // Enable Clock for TIM3
    AFIO -> MAPR &= 0xF8FFFFFF; // Disable JTAG and enable SWD
    AFIO -> MAPR |= 0x02000000; // Disable JTAG and enable SWD

    gpio_init(GPIOA, GPIO_PIN_0, INPUT_PULL_UP_DOWN, GPIO_PULL_DOWN);
    gpio_init(GPIOA, GPIO_PIN_1, INPUT_PULL_UP_DOWN, GPIO_PULL_DOWN);
    gpio_init(GPIOA, GPIO_PIN_2, INPUT_PULL_UP_DOWN, GPIO_PULL_DOWN);
    gpio_init(GPIOA, GPIO_PIN_6, OUTPUT_10MHZ_AF_PUSH_PULL, GPIO_NO_PULL);
    gpio_init(GPIOA, GPIO_PIN_7, OUTPUT_10MHZ_AF_PUSH_PULL, GPIO_NO_PULL);

    uint8_t cycle_value = 0U;
    volatile GPIO_Value_t direction_old = 0U;

    delay_init();
    
    while (1) {
        volatile GPIO_Value_t button_state_direction = gpio_read(GPIOA, GPIO_PIN_0);
        volatile GPIO_Value_t button_state_up = gpio_read(GPIOA, GPIO_PIN_1);
        volatile GPIO_Value_t button_state_down = gpio_read(GPIOA, GPIO_PIN_2);

        if (button_state_direction == GPIO_HIGH) {
            if (direction_old == 0U) {
                direction_old = 1U;
                for (; cycle_value > 0U; cycle_value--) {
                    pwm_begin(GPIOA_PIN_6, cycle_value, 1000);
                    delay_ms(10);
                }
            } else if (direction_old == 1U) {
                direction_old = 0U;
                for (; cycle_value > 0U; cycle_value--) {
                    pwm_begin(GPIOA_PIN_7, cycle_value, 1000);
                    delay_ms(10);
                }
            }
        }

        if (button_state_up == GPIO_HIGH && cycle_value < 100U) {
            cycle_value += 1U;
        } else if (button_state_down == GPIO_HIGH && cycle_value > 0U) {
            cycle_value -= 1U;
        }

        if (direction_old == 0U) {
            pwm_begin(GPIOA_PIN_6, cycle_value, 1000);
        } else if (direction_old == 1U) {
            pwm_begin(GPIOA_PIN_7, cycle_value, 1000);
        }

        delay_ms(100);
    }
}