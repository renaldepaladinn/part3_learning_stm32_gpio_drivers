#ifndef DEVICE_DRIVERS_USART_H
#define DEVICE_DRIVERS_USART_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>

typedef enum {
    USART1_PA9_PA10 = 0U,
    USART2_PA2_PA3,
    USART3_PB10_PB11
} USART_CH_TypeDef;

void usart_init(USART_CH_TypeDef channel, uint32_t baudrate);
void usart_send(USART_CH_TypeDef channel, char msg);

#endif // DEVICE_DRIVERS_USART_H