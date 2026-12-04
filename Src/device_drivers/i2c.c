#include <device_drivers/i2c.h>

void i2c_init(I2C_CH_TypeDef channel) {
    I2C_TypeDef *CH_I2C = 0U;
    switch (channel) {
        case I2C_PB6_PB7:
            gpio_init(GPIOB, GPIO_PIN_6, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SCL
            gpio_init(GPIOB, GPIO_PIN_7, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SDA
            RCC -> APB1ENR |= RCC_APB1ENR_I2C1EN; // Enable I2C1 clock
            CH_I2C = I2C1;
            break;
        case I2C_PB8_PB9:
            AFIO -> MAPR &= ~AFIO_MAPR_I2C1_REMAP; // Clear I2C1 remap bits
            AFIO -> MAPR |= AFIO_MAPR_I2C1_REMAP; // Set I2C1 remap bits
            gpio_init(GPIOB, GPIO_PIN_8, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SCL
            gpio_init(GPIOB, GPIO_PIN_9, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SDA
            RCC -> APB1ENR |= RCC_APB1ENR_I2C1EN; // Enable I2C2 clock
            CH_I2C = I2C1;
            break;
        case I2C_PB10_PB11:
            gpio_init(GPIOB, GPIO_PIN_10, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SCL
            gpio_init(GPIOB, GPIO_PIN_11, OUTPUT_50MHZ_AF_OPEN_DRAIN, GPIO_NO_PULL); // SDA
            RCC -> APB1ENR |= RCC_APB1ENR_I2C2EN; // Enable I2C2 clock
            CH_I2C = I2C2;
            break;
    }   
    CH_I2C -> CR1 &= ~I2C_CR1_PE; // Disable I2C peripheral
    CH_I2C -> CR2 &= ~I2C_CR2_FREQ; // Clear frequency
    CH_I2C -> CR2 |= (32U << I2C_CR2_FREQ_Pos);
    CH_I2C -> TRISE = 33U; //Set TRISE for clock 32MHz
	CH_I2C -> CCR = 160U; //Set CCR to 160
    CH_I2C -> CR1 |= I2C_CR1_PE; // Enable I2C peripheral
}

uint8_t i2c_check_address(I2C_CH_TypeDef channel, uint8_t address) {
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
    /*Clear AF status*/
    CH_I2C -> SR1 &= ~I2C_SR1_AF;    
    /*Clear Data Register for I2C Address*/
    CH_I2C -> DR = 0U;
    /*Start Condition*/
    CH_I2C -> CR1 |= I2C_CR1_START;
    while (!(CH_I2C -> SR1 & I2C_SR1_SB)) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return 0U;
        }
    }
    /*Set I2C Address to Data Register*/
    CH_I2C -> DR |= (address << 1U);
    while (!(CH_I2C -> SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
        if (--timeout == 0U) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
            return 0U;
        }
    }
    /*Wait until Acknowlage*/
    if (CH_I2C->SR1 & I2C_SR1_AF) {
        CH_I2C->SR1 &= ~I2C_SR1_AF;
        CH_I2C->CR1 |= I2C_CR1_STOP;
        return 0U; // NACK
    }
    /*Stop Condition*/
    CH_I2C -> CR1 |= I2C_CR1_STOP;
    /*Return address*/
    return address; //ACK 
}

uint8_t i2c_scan_bus(I2C_CH_TypeDef channel) {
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
    for (uint8_t address = 0x08U; address < 0x78U; address++) {
        /*Clear AF status*/
        CH_I2C -> SR1 &= ~I2C_SR1_AF;    
        /*Clear Data Register for I2C Address*/
        CH_I2C -> DR = 0U;
        /*Start Condition*/
        CH_I2C -> CR1 |= I2C_CR1_START;
        while (!(CH_I2C -> SR1 & I2C_SR1_SB)) {
            if (--timeout == 0U) {
                CH_I2C->CR1 |= I2C_CR1_STOP;
                return 0U;
            }
        }
        /*Set I2C Address to Data Register*/
        CH_I2C -> DR |= (address << 1U);
        while (!(CH_I2C -> SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
            if (--timeout == 0U) {
                CH_I2C->CR1 |= I2C_CR1_STOP;
                return 0U;
            }
        }
        /*Wait until Acknowlage*/
        if (CH_I2C->SR1 & I2C_SR1_AF) {
            CH_I2C->CR1 |= I2C_CR1_STOP;
        } else {
            /* Clear ADDR */
            (void)CH_I2C->SR1;
            (void)CH_I2C->SR2;
            /*Stop Condition*/
            CH_I2C -> CR1 |= I2C_CR1_STOP;
            while (CH_I2C->SR2 & I2C_SR2_BUSY) {
                if (--timeout == 0U) {
                    return 0U;
                }
            }
            return address;
        }
        delay_us(100);
    }
    return 0U;
}