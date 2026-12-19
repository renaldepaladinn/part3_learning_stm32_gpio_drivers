#include "device_drivers/gpio.h"
#include "device_headers/stm32f103xb.h"
#include <device_drivers/spi.h>
#include <stdint.h>

void spi_init(SPI_Type_t type) {
    SPI_TypeDef *spi = 0U;
    if (type == 0U) {
        RCC -> APB2ENR |= RCC_APB2ENR_SPI1EN;
        spi = SPI1;
    } else if (type == 1U) {
        RCC -> APB1ENR |= RCC_APB1ENR_SPI2EN;
        spi = SPI2;
    }
    spi -> CR1 &= ~(SPI_CR1_BR | SPI_CR1_CPOL | SPI_CR1_CPHA | SPI_CR1_DFF | SPI_CR1_LSBFIRST | SPI_CR1_MSTR | SPI_CR1_SPE | SPI_CR1_BIDIMODE | SPI_CR1_RXONLY);
    spi->CR1 = (2U << SPI_CR1_BR_Pos) | SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI;
    spi -> CR1 |= SPI_CR1_SPE;
}

void spi_tx_8bit(SPI_Type_t type, uint8_t data) {
    SPI_TypeDef *spi = 0U;
    if (type == 0U) {
        spi = SPI1;
    } else if (type == 1U) {
        spi = SPI2;
    }
    while (!(spi -> SR & SPI_SR_TXE));
    *((volatile uint8_t *)&spi -> DR) = data;
    while (!(spi -> SR & SPI_SR_TXE));
    while(spi -> SR & SPI_SR_BSY);
}

uint8_t spi_rx_8bit(SPI_Type_t type) {
    SPI_TypeDef *spi = 0U;
    uint8_t data = 0U;
    if (type == 0U) {
        spi = SPI1;
    } else if (type == 1U) {
        spi = SPI2;
    }
    while (!(spi -> SR & SPI_SR_RXNE));
    data = *((volatile uint8_t *)&spi->DR);
    while (spi -> SR & SPI_SR_RXNE);
    return data;
}

uint8_t spi_transfer_8bit(SPI_Type_t type, uint8_t data) {
    SPI_TypeDef *spi = 0U;
    if (type == 0U) {
        spi = SPI1;
    } else if (type == 1U) {
        spi = SPI2;
    }
    while (!(spi -> SR & SPI_SR_TXE));
    *((volatile uint8_t *)&spi -> DR) = data;
    while (!(spi -> SR & SPI_SR_RXNE));
    return *((volatile uint8_t *)&spi->DR);
}

void cs_low(SPI_Type_t type) {
    GPIO_TypeDef *gpio = 0U;
    GPIO_Pin_t pin = 0U;
    if (type == 0U) {
        gpio = GPIOA;
        pin = GPIO_PIN_4;
    } else if (type == 1U) {
        gpio = GPIOB;
        pin = GPIO_PIN_12;
    }
    gpio_write(gpio, pin, GPIO_LOW);
}
void cs_high(SPI_Type_t type) {
    GPIO_TypeDef *gpio = 0U;
    GPIO_Pin_t pin = 0U;
    if (type == 0U) {
        gpio = GPIOA;
        pin = GPIO_PIN_4;
    } else if (type == 1U) {
        gpio = GPIOB;
        pin = GPIO_PIN_12;
    }
    gpio_write(gpio, pin, GPIO_HIGH);
}