#include "device_drivers/gpio.h"
#include "device_headers/stm32f103xb.h"
#include <device_drivers/interrupts.h>
#include <stdint.h>

void exti_init(GPIO_Port_t gpio, GPIO_Pin_t pin, TRIG_Type_t trig) {
    uint8_t exticr_temp = 0U;
    if (pin >= 0U && pin <= 3U) {
        exticr_temp = 1U;
    } else if (pin >= 4U && pin <= 7U) {
        exticr_temp = 2U;
    } else if (pin >= 8U && pin <= 11U) {
        exticr_temp = 3U;
    } else if (pin >= 12U && pin <= 15U) {
        exticr_temp = 4U;
    }
    AFIO -> EXTICR[exticr_temp] |= exti_config[pin][gpio];
    EXTI -> IMR |= interrupt_mask[pin];
    switch (trig) {
        case RISE_TRIG: 
            EXTI -> FTSR &= ~(fall_trig_select[pin]);
            EXTI -> RTSR |= rise_trig_select[pin];
            break;
        case FALL_TRIG:
            EXTI -> RTSR &= ~(rise_trig_select[pin]);
            EXTI -> FTSR |= fall_trig_select[pin];
            break;
    }
    EXTI -> PR = pending_register[pin];
    NVIC_EnableIRQ(enable_irq[pin]);
}

void exti_irqhandler(GPIO_Port_t gpio, GPIO_Pin_t pin) {
    if (EXTI -> PR & pending_register[pin]) {
        EXTI -> PR = pending_register[pin];
        // Turn OFF RED LED
        GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_LOW);
        // Turn ON GREEN LED
        GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_HIGH);
    }
}