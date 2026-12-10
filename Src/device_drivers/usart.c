#include "device_headers/stm32f103xb.h"
#include <device_drivers/usart.h>
#include <stdint.h>

void usart_init(USART_CH_TypeDef channel, uint32_t baudrate) {
    USART_TypeDef *CH_USART = 0U;
    switch (channel) {
        case USART1_PA9_PA10:
            gpio_init(GPIOA, GPIO_PIN_9, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // TX
            gpio_init(GPIOA, GPIO_PIN_10, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // RX
            RCC -> APB2ENR |= RCC_APB2ENR_USART1EN; // Enable USART1 clock
            CH_USART = USART1;
            break;
        case USART2_PA2_PA3:
            gpio_init(GPIOA, GPIO_PIN_2, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // TX
            gpio_init(GPIOA, GPIO_PIN_3, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // RX
            RCC -> APB1ENR |= RCC_APB1ENR_USART2EN; // Enable USART2 clock
            CH_USART = USART2;
            break;
        case USART3_PB10_PB11:
            gpio_init(GPIOB, GPIO_PIN_10, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // TX
            gpio_init(GPIOB, GPIO_PIN_11, OUTPUT_50MHZ_AF_PUSH_PULL, GPIO_NO_PULL); // RX
            RCC -> APB1ENR |= RCC_APB1ENR_USART3EN; // Enable USART3 clock
            CH_USART = USART3;
            break;
    }
    CH_USART -> CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
    CH_USART -> CR1 |= ~(USART_CR1_M);  
    CH_USART -> CR2 |= ~(USART_CR2_STOP_0);
    CH_USART -> CR3 = USART_CR3_DMAT | USART_CR3_DMAR;
    float usartdiv = (float)(64000000/(16.0f * baudrate));
    uint16_t mantissa = (uint16_t)(usartdiv);
    uint16_t fraction = (uint16_t)(((usartdiv - mantissa) * 16.0f) + 0.5f);
    CH_USART -> BRR = (mantissa << 4U) | fraction;
}

void usart_send(USART_CH_TypeDef channel, char msg) {
    USART_TypeDef *CH_USART = 0U;
    switch (channel) {
        case USART1_PA9_PA10:
            CH_USART = USART1;
            break;
        case USART2_PA2_PA3:
            CH_USART = USART2;
            break;
        case USART3_PB10_PB11:
            CH_USART = USART3;
            break;
    }
    while(!(CH_USART -> SR & USART_SR_TXE));
    CH_USART -> DR = msg;
    while(!(CH_USART -> SR & USART_SR_TC));
}

char usart_receive(USART_CH_TypeDef channel) {
    USART_TypeDef *CH_USART = 0U;
    switch (channel) {
        case USART1_PA9_PA10:
            CH_USART = USART1;
            break;
        case USART2_PA2_PA3:
            CH_USART = USART2;
            break;
        case USART3_PB10_PB11:
            CH_USART = USART3;
            break;
    }
    while(!(CH_USART -> SR & USART_SR_RXNE));
    return ((char)CH_USART -> DR);
}

void usart_print(USART_CH_TypeDef channel, char *str) {
    USART_TypeDef *CH_USART = 0U;
    switch (channel) {
        case USART1_PA9_PA10:
            CH_USART = USART1;
            break;
        case USART2_PA2_PA3:
            CH_USART = USART2;
            break;
        case USART3_PB10_PB11:
            CH_USART = USART3;
            break;
    }
    while (*str != '\0') {
        usart_send(channel, *str);
        str++;
    }
}