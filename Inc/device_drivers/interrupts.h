#ifndef DEVICE_DRIVERS_INTERRUPTS_H
#define DEVICE_DRIVERS_INTERRUPTS_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>

typedef enum {
    RISE_TRIG = 0U,
    FALL_TRIG
}TRIG_Type_t;

void exti_init(GPIO_TypeDef gpio,GPIO_Pin_t pin, TRIG_Type_t trig);

#endif // DEVICE_DRIVERS_INTERRUPTS_H