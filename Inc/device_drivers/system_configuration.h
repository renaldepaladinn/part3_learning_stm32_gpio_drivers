#ifndef DEVICE_DRIVERS_SYSTEM_CONFIGURATION_H
#define DEVICE_DRIVERS_SYSTEM_CONFIGURATION_H

#include <device_headers/stm32f103xb.h>

void clocks_64MHz_init(void);
void jtag_disable(void);
#endif // DEVICE_DRIVERS_SYSTEM_CONFIGURATION_H