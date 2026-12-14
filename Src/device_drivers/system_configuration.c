#include "device_headers/stm32f103xb.h"
#include <device_drivers/system_configuration.h>

void clocks_64MHz_init() {
    RCC -> CR |= RCC_CR_HSION;
    while (!(RCC -> CR & RCC_CR_HSIRDY));

    FLASH -> ACR &= ~FLASH_ACR_LATENCY;
    FLASH -> ACR |= FLASH_ACR_LATENCY_2;
    FLASH->ACR |= FLASH_ACR_PRFTBE;

    RCC -> CR &= ~RCC_CR_PLLON;
    while (RCC -> CR & RCC_CR_PLLRDY);

    RCC -> CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL | RCC_CFGR_PPRE1 | RCC_CFGR_HPRE | RCC_CFGR_ADCPRE);

    RCC -> CFGR |= RCC_CFGR_PLLMULL16 | RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_ADCPRE_DIV6;

    RCC-> CR |= RCC_CR_PLLON;
    while (!(RCC -> CR & RCC_CR_PLLRDY));

    RCC -> CFGR &= ~RCC_CFGR_SW;
    RCC -> CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC -> CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}

void jtag_disable(void) {
    AFIO -> MAPR &= 0xF8FFFFFF; // Disable JTAG and enable SWD
    AFIO -> MAPR |= 0x02000000; // Disable JTAG and enable SWD
}