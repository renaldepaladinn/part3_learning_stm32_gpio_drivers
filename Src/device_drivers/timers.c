#include <device_drivers/timers.h>

void pwm_begin(TIM_CHANNEL_TypeDef channel, uint8_t cycle, uint32_t freq) {
    RCC -> APB1ENR |= 0x02U; // Enable Clock for TIM3
    TIM3 -> CR1 |= 0x80U; // Enable Auto-Reload Preload
    switch (channel) {
        case GPIOA_PIN_6:
            TIM3 -> CCMR1 |= 0x0068U; // Set PWM mode 1 on channel 1 and enable preload
            TIM3 -> CCER |= 0x0001U; // Enable output for channel 1
            break;
        case GPIOA_PIN_7:
            TIM3 -> CCMR1 |= 0x6800U; // Set PWM mode 1 on channel 2 and enable preload
            TIM3 -> CCER |= 0x0010U; // Enable output for channel 2
            break;
        case GPIOB_PIN_0:
            TIM3 -> CCMR2 |= 0x0068U; // Set PWM mode 1 on channel 3 and enable preload
            TIM3 -> CCER |= 0x0100U; // Enable output for channel 3
            break;
        case GPIOB_PIN_1:
            TIM3 -> CCMR2 |= 0x6800U; // Set PWM mode 1 on channel 4 and enable preload
            TIM3 -> CCER |= 0x1000U; // Enable output for channel 4
            break;
    }
    TIM3 -> CNT |= 0x00U; // Reset counter
    TIM3 -> PSC = 64U - 1U; // Set prescaler to divide clock by 8000
    uint32_t arr_value = CLOCK_1MHZ / freq;
    TIM3 -> ARR = arr_value - 1U; // Set auto-reload value for 100 Hz PWM frequency
    uint32_t ccr_value = (arr_value * cycle) / 100U;
    switch (channel) {
        case GPIOA_PIN_6:
            TIM3 -> CCR1 = ccr_value; // Set compare value 
            break;
        case GPIOA_PIN_7:
            TIM3 -> CCR2 = ccr_value; // Set compare value 
            break;
        case GPIOB_PIN_0:
            TIM3 -> CCR3 = ccr_value; // Set compare value 
            break;
        case GPIOB_PIN_1:
            TIM3 -> CCR4 = ccr_value; // Set compare value for 
            break;
    }
    TIM3 -> EGR |= 0x01U; // Generate an update event to reload the prescaler value immediately
    TIM3 -> CR1 |= 0x01U; // Enable counter
}