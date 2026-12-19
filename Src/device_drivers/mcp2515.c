#include "device_drivers/spi.h"
#include <device_drivers/mcp2515.h>
#include <stdint.h>

void mcp2515_reset(void) {
    cs_low(SPI_1);
    spi_tx_8bit(SPI_1, 0xC0);
    cs_high(SPI_1);
}
uint8_t mcp2515_read(uint8_t address) {
    uint8_t data = 0U;
    cs_low(SPI_1);
    // spi_transfer_8bit(SPI_1, 0x03);
    // spi_transfer_8bit(SPI_1, address);
    // data = spi_transfer_8bit(SPI_1, 0x00);
    data = spi_transfer_8bit(SPI_1, 0x03);
    data = spi_transfer_8bit(SPI_1, address);
    data = spi_transfer_8bit(SPI_1, 0x00);
    cs_high(SPI_1);
    return data;
}

void mcp2515_write(uint8_t address, uint8_t data) {
    cs_low(SPI_1);
    spi_tx_8bit(SPI_1, 0x02);
    spi_tx_8bit(SPI_1, address);
    spi_tx_8bit(SPI_1, data);
    cs_high(SPI_1);
}