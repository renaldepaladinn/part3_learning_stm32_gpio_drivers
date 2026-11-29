#ifndef DEVICE_DRIVERS_TIMERS_H
#define DEVICE_DRIVERS_TIMERS_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>

#define CLOCK_1MHZ 1000000U

typedef enum {
    CH1 = 0U,
    CH2,
    CH3,
    CH4
}TIM_CHANNEL_TypeDef;


void pwm_init(TIM_CHANNEL_TypeDef channel); 
void pwm_begin(uint8_t cycle, uint32_t freq);

#endif // DEVICE_DRIVERS_TIMERS_H