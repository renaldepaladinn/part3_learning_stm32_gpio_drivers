#include "device_drivers/utilities.h"
#include "device_headers/stm32f103xb.h"
#include <stdint.h>
#include <device_drivers/adc.h>

void adc_init(void) {
    RCC -> APB2ENR &= ~(RCC_APB2ENR_ADC1EN | RCC_APB2ENR_ADC2EN);
    RCC -> APB2ENR |= RCC_APB2ENR_ADC1EN | RCC_APB2ENR_ADC2EN;
    ADC1->CR1 = 0U;
    ADC1->CR2 = 0U;
    ADC1 -> CR2 &= ~(ADC_CR2_ADON);
    ADC1 -> CR2 |= ADC_CR2_ADON;
    delay_us(1000);
    ADC1 -> CR2 |= ADC_CR2_RSTCAL;
    while (ADC1->CR2 & ADC_CR2_RSTCAL);
    ADC1 -> CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL);
}

void single_mode(GPIO_Port_t gpio, GPIO_Pin_t pin) {
    ADC1 -> SQR1 &= ~ADC_SQR1_L;
    ADC1 -> SQR1 |= (0x0U << ADC_SQR1_L_Pos);
    ADC1 -> SQR3 &= ~ADC_SQR3_SQ1;
    ADC1 -> SQR3 = (pin << ADC_SQR3_SQ1_Pos);
    if (pin <= 9U) {
        ADC1 -> SMPR2 &= ~(0x7U << (pin * 3U));
        ADC1 -> SMPR2 |=  (0x7U << (pin * 3U));
    }
    else if (pin <= 17U && pin >= 10U) {
        uint32_t position = (pin - 10U) * 3U;
        ADC1 -> SMPR1 &= ~(0x7U << position);
        ADC1 -> SMPR1 |=  (0x7U << position);
    }
    ADC1 -> CR2 &= ~(ADC_CR2_EXTTRIG);
    ADC1 -> CR2 |= ADC_CR2_EXTTRIG;
    ADC1 -> CR2 &= ~(ADC_CR2_EXTSEL);
    ADC1 -> CR2 |= ADC_CR2_EXTSEL;
    ADC1 -> CR2 &= ~(ADC_CR2_CONT);
}

uint32_t adc_read(void) {
    ADC1->SR &= ~ADC_SR_EOC;
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1 -> CR2 |= ADC_CR2_SWSTART;
    while (!(ADC1 -> SR & ADC_SR_EOC));
    return (ADC1 -> DR & ADC_DR_DATA);
}
    