#include <device_drivers/ssd1306.h>
uint8_t ssd1306_buffer[128 * 8];

void ssd1306_init(I2C_CH_TypeDef channel, uint8_t address) {
    ssd1306_cmd(channel, address, 0xAE);
    ssd1306_cmd(channel, address, 0x20);
    ssd1306_cmd(channel, address, 0x00);
    ssd1306_cmd(channel, address, 0xA1);
    ssd1306_cmd(channel, address, 0xC8);
    ssd1306_cmd(channel, address, 0x81);
    ssd1306_cmd(channel, address, 0x7F);
    ssd1306_cmd(channel, address, 0xA6);
    ssd1306_cmd(channel, address, 0xA8);
    ssd1306_cmd(channel, address, 0x3F);
    ssd1306_cmd(channel, address, 0xD3);
    ssd1306_cmd(channel, address, 0x00);
    ssd1306_cmd(channel, address, 0xD5);
    ssd1306_cmd(channel, address, 0x80);
    ssd1306_cmd(channel, address, 0x8D);
    ssd1306_cmd(channel, address, 0x14);
    ssd1306_cmd(channel, address, 0xAF);
}

void ssd1306_cmd(I2C_CH_TypeDef channel, uint8_t address, uint8_t cmd) {
    i2c_ssd1306_write(channel, address, SSD1306_CMD, cmd);
}

void ssd1306_data(I2C_CH_TypeDef channel, uint8_t address, uint8_t data) {
    i2c_ssd1306_write(channel, address, SSD1306_DATA, data);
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
            return;
        }
    }
    /*Set I2C Address to Data Register*/
    CH_I2C -> DR = (address << 1U);
    while (!(CH_I2C -> SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }

    if (CH_I2C->SR1 & I2C_SR1_ADDR) {
        volatile uint32_t temp;
        temp = CH_I2C->SR1;
        temp = CH_I2C->SR2;
        (void)temp;
    }

    /*Wait until Acknowlage*/
    if (CH_I2C->SR1 & I2C_SR1_AF) {
        CH_I2C->SR1 &= ~I2C_SR1_AF;
        CH_I2C->CR1 |= I2C_CR1_STOP;
        return;
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }
    CH_I2C -> DR = control_byte;
    while ((CH_I2C -> SR1 & I2C_SR1_AF)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }
    CH_I2C -> DR = data;
    while ((CH_I2C -> SR1 & I2C_SR1_AF)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }
    while (!(CH_I2C -> SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return;
        }
    }
    /*Stop Condition*/
    CH_I2C -> CR1 |= I2C_CR1_STOP;
}

void ssd1306_clear(I2C_CH_TypeDef channel, uint8_t address) {
    ssd1306_cmd(channel, address, 0x21);
    ssd1306_cmd(channel, address, 0);
    ssd1306_cmd(channel, address, 127);
    ssd1306_cmd(channel, address, 0x22);
    ssd1306_cmd(channel, address, 0);
    ssd1306_cmd(channel, address, 7);

    for (uint16_t i = 0; i < 1024; i++) {
        i2c_ssd1306_write(channel, address, SSD1306_DATA, 0x00);
    }
}

void ssd1306_clear_buffer(void) {
    for (uint16_t i = 0; i < 1024; i++) {
        ssd1306_buffer[i] = 0U;
    }
}

void ssd1306_update(I2C_CH_TypeDef channel, uint8_t address) {
    for (uint16_t i = 0; i < 1024; i++) {
        ssd1306_data(channel, address, ssd1306_buffer[i]);
    }
}

void ssd1306_draw_pixel(int x, int y) {
    if (x < 0 || x > 128 || y < 0 || y > 63) {
        return;
    }
    uint16_t index = (uint16_t)(x + ((y/8)*128));
    uint8_t bit = (uint8_t)(1U << (y % 8));
    ssd1306_buffer[index] = bit;
}