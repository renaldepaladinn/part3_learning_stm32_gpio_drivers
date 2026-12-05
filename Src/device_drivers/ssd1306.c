#include <device_drivers/ssd1306.h>

void ssd1306_init(I2C_CH_TypeDef channel_i2c, uint8_t address_i2c) {
    ssd1306_cmd(channel_i2c, address_i2c, 0xAF);
}

void ssd1306_cmd(I2C_CH_TypeDef channel_driver, uint8_t address_driver, uint8_t cmd_driver) {
    i2c_ssd1306_write(channel_driver, address_driver, SSD1306_CMD, cmd_driver);
}

void i2c_ssd1306_write(I2C_CH_TypeDef channel, uint8_t address, uint8_t control_byte, uint8_t data) {
    I2C_TypeDef *CH_I2C = 0U;
    uint32_t timeout = 100000U;
    switch (channel) {
        case I2C_PB6_PB7:
            CH_I2C = I2C1;
            break;
        case I2C_PB8_PB9:
            CH_I2C = I2C1;
            break;
        case I2C_PB10_PB11:
            CH_I2C = I2C2;
            break;
    }
    CH_I2C -> SR1 &= ~I2C_SR1_AF;
    CH_I2C -> CR1 |= I2C_CR1_START;
    while (!(CH_I2C -> SR1 & I2C_SR1_SB)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    /*Set I2C Address to Data Register*/
    CH_I2C -> DR |= (address << 1U);
    while (!(CH_I2C -> SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    /*Wait until Acknowlage*/
    if (CH_I2C->SR1 & I2C_SR1_AF) {
        CH_I2C->SR1 &= ~I2C_SR1_AF;
        CH_I2C->CR1 |= I2C_CR1_STOP;
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    CH_I2C -> DR |= (control_byte << 0U);
    while ((CH_I2C -> SR1 & I2C_SR1_AF)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    CH_I2C -> DR |= (data << 0U);
    while ((CH_I2C -> SR1 & I2C_SR1_AF)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        }
    }
    /*Stop Condition*/
    CH_I2C -> CR1 |= I2C_CR1_STOP;
}