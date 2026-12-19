#ifndef DEVICE_DRIVERS_SPI_H
#define DEVICE_DRIVERS_SPI_H

#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/gpio.h>

typedef enum {
    SPI_1 = 0U,
    SPI_2
}SPI_Type_t;

void spi_init(SPI_Type_t type);
void spi_tx_8bit(SPI_Type_t type, uint8_t data);
uint8_t spi_rx_8bit(SPI_Type_t type);
uint8_t spi_transfer_8bit(SPI_Type_t type, uint8_t data);
void cs_low(SPI_Type_t type);
void cs_high(SPI_Type_t type);

#endif // DEVICE_DRIVERS_SPI_H