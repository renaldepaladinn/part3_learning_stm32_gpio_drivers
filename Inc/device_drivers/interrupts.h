#ifndef DEVICE_DRIVERS_INTERRUPTS_H
#define DEVICE_DRIVERS_INTERRUPTS_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>

typedef enum {
    RISE_TRIG = 0U,
    FALL_TRIG
}TRIG_Type_t;

extern const uint32_t exti_config[16][3];
extern const uint32_t interrupt_mask[19];
extern const uint32_t rise_trig_select[19];
extern const uint32_t fall_trig_select[19];
extern const uint32_t pending_register[19];
extern const uint32_t enable_irq[16];

void exti_init(GPIO_Port_t gpio, GPIO_Pin_t pin, TRIG_Type_t trig);
void exti_irqhandler(GPIO_Pin_t pin);

#endif // DEVICE_DRIVERS_INTERRUPTS_H