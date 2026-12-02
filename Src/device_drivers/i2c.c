#include <device_drivers/i2c.h>

void i2c_init(void) {
    I2C1 -. CR1 &=  ~I2C_CR1_PE; // Disable I2C peripheral
}