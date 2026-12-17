#include "device_drivers/gpio.h"
#include "device_headers/stm32f103xb.h"
#include <device_drivers/spi.h>

void spi_init(SPI_Type_t type) {
    SPI_TypeDef *spi = 0U;
    if (type == 0U) {
        RCC -> APB2ENR &= ~RCC_APB2ENR_SPI1EN;
        RCC -> APB2ENR |= RCC_APB2ENR_SPI1EN;
        spi = SPI1;
    } else if (type == 1U) {
        RCC -> APB1ENR &= ~RCC_APB1ENR_SPI2EN;
        RCC -> APB1ENR |= RCC_APB1ENR_SPI2EN;
        spi = SPI2;
    }

    spi -> CR1 &= ~SPI_CR1_BR;
    spi -> CR1 |= (2U << SPI_CR1_BR_Pos);
    spi -> CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA);
    
}