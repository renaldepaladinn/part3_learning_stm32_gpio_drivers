#ifndef DEVICE_DRIVERS_ADC_H
#define DEVICE_DRIVERS_ADC_H

#include "device_drivers/gpio.h"
#include <stdint.h>
#include <device_headers/stm32f103xb.h>
#include <device_drivers/utilities.h>

void adc_init(void);
void single_mode(GPIO_Port_t gpio, GPIO_Pin_t pin);  
uint32_t adc_read(void);

#endif // DEVICE_DRIVERS_ADC_H