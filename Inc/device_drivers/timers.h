#ifndef DEVICE_DRIVERS_TIMERS_H
#define DEVICE_DRIVERS_TIMERS_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>

#define CLOCK_1MHZ 1000000U

typedef enum {
    GPIOA_PIN_6 = 0U,
    GPIOA_PIN_7,
    GPIOB_PIN_0,
    GPIOB_PIN_1
}TIM_CHANNEL_TypeDef;

void pwm_begin(TIM_CHANNEL_TypeDef channel,uint8_t cycle, uint32_t freq);

#endif // DEVICE_DRIVERS_TIMERS_H