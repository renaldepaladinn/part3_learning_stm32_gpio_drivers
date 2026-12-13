#include <device_drivers/interrupts.h>

const uint32_t exti_config[16][3] = {
    {AFIO_EXTICR1_EXTI0_PA, AFIO_EXTICR1_EXTI0_PB, AFIO_EXTICR1_EXTI0_PC},
    {AFIO_EXTICR1_EXTI1_PA, AFIO_EXTICR1_EXTI1_PB, AFIO_EXTICR1_EXTI1_PC},
    {AFIO_EXTICR1_EXTI2_PA, AFIO_EXTICR1_EXTI2_PB, AFIO_EXTICR1_EXTI2_PC},
    {AFIO_EXTICR1_EXTI3_PA, AFIO_EXTICR1_EXTI3_PB, AFIO_EXTICR1_EXTI3_PC},
    {AFIO_EXTICR2_EXTI4_PA, AFIO_EXTICR2_EXTI4_PB, AFIO_EXTICR2_EXTI4_PC},
    {AFIO_EXTICR2_EXTI5_PA, AFIO_EXTICR2_EXTI5_PB, AFIO_EXTICR2_EXTI5_PC},
    {AFIO_EXTICR2_EXTI6_PA, AFIO_EXTICR2_EXTI6_PB, AFIO_EXTICR2_EXTI6_PC},
    {AFIO_EXTICR2_EXTI7_PA, AFIO_EXTICR2_EXTI7_PB, AFIO_EXTICR2_EXTI7_PC},
    {AFIO_EXTICR3_EXTI8_PA, AFIO_EXTICR3_EXTI8_PB, AFIO_EXTICR3_EXTI8_PC},
    {AFIO_EXTICR3_EXTI9_PA, AFIO_EXTICR3_EXTI9_PB, AFIO_EXTICR3_EXTI9_PC},
    {AFIO_EXTICR3_EXTI10_PA, AFIO_EXTICR3_EXTI10_PB, AFIO_EXTICR3_EXTI10_PC},
    {AFIO_EXTICR3_EXTI11_PA, AFIO_EXTICR3_EXTI11_PB, AFIO_EXTICR3_EXTI11_PC},
    {AFIO_EXTICR4_EXTI12_PA, AFIO_EXTICR4_EXTI12_PB, AFIO_EXTICR4_EXTI12_PC},
    {AFIO_EXTICR4_EXTI13_PA, AFIO_EXTICR4_EXTI13_PB, AFIO_EXTICR4_EXTI13_PC},
    {AFIO_EXTICR4_EXTI14_PA, AFIO_EXTICR4_EXTI14_PB, AFIO_EXTICR4_EXTI14_PC},
    {AFIO_EXTICR4_EXTI15_PA, AFIO_EXTICR4_EXTI15_PB, AFIO_EXTICR4_EXTI15_PC}
};

const uint32_t interrupt_mask[19] = {
    EXTI_IMR_MR0,
    EXTI_IMR_MR1,
    EXTI_IMR_MR2,
    EXTI_IMR_MR3,
    EXTI_IMR_MR4,
    EXTI_IMR_MR5,
    EXTI_IMR_MR6,
    EXTI_IMR_MR7,
    EXTI_IMR_MR8,
    EXTI_IMR_MR9,
    EXTI_IMR_MR10,
    EXTI_IMR_MR11,
    EXTI_IMR_MR12,
    EXTI_IMR_MR13,
    EXTI_IMR_MR14,
    EXTI_IMR_MR15,
    EXTI_IMR_MR16,
    EXTI_IMR_MR17,
    EXTI_IMR_MR18
};

const uint32_t rise_trig_select[19] = {
    EXTI_RTSR_TR0,
    EXTI_RTSR_TR1,
    EXTI_RTSR_TR2,
    EXTI_RTSR_TR3,
    EXTI_RTSR_TR4,
    EXTI_RTSR_TR5,
    EXTI_RTSR_TR6,
    EXTI_RTSR_TR7,
    EXTI_RTSR_TR8,
    EXTI_RTSR_TR9,
    EXTI_RTSR_TR10,
    EXTI_RTSR_TR11,
    EXTI_RTSR_TR12,
    EXTI_RTSR_TR13,
    EXTI_RTSR_TR14,
    EXTI_RTSR_TR15,
    EXTI_RTSR_TR16,
    EXTI_RTSR_TR17,
    EXTI_RTSR_TR18
};

const uint32_t fall_trig_select[19] = {
    EXTI_FTSR_TR0,
    EXTI_FTSR_TR1,
    EXTI_FTSR_TR2,
    EXTI_FTSR_TR3,
    EXTI_FTSR_TR4,
    EXTI_FTSR_TR5,
    EXTI_FTSR_TR6,
    EXTI_FTSR_TR7,
    EXTI_FTSR_TR8,
    EXTI_FTSR_TR9,
    EXTI_FTSR_TR10,
    EXTI_FTSR_TR11,
    EXTI_FTSR_TR12,
    EXTI_FTSR_TR13,
    EXTI_FTSR_TR14,
    EXTI_FTSR_TR15,
    EXTI_FTSR_TR16,
    EXTI_FTSR_TR17,
    EXTI_FTSR_TR18
};

const uint32_t pending_register[19]= {
    EXTI_PR_PR0,
    EXTI_PR_PR1,
    EXTI_PR_PR2,
    EXTI_PR_PR3,
    EXTI_PR_PR4,
    EXTI_PR_PR5,
    EXTI_PR_PR6,
    EXTI_PR_PR7,
    EXTI_PR_PR8,
    EXTI_PR_PR9,
    EXTI_PR_PR10,
    EXTI_PR_PR11,
    EXTI_PR_PR12,
    EXTI_PR_PR13,
    EXTI_PR_PR14,
    EXTI_PR_PR15,
    EXTI_PR_PR16,
    EXTI_PR_PR17,
    EXTI_PR_PR18
};

const uint32_t enable_irq[16] = {
    EXTI0_IRQn,
    EXTI1_IRQn,
    EXTI2_IRQn,
    EXTI3_IRQn,
    EXTI4_IRQn,
    EXTI9_5_IRQn,
    EXTI9_5_IRQn,
    EXTI9_5_IRQn,
    EXTI9_5_IRQn,
    EXTI9_5_IRQn,
    EXTI15_10_IRQn,
    EXTI15_10_IRQn,
    EXTI15_10_IRQn,
    EXTI15_10_IRQn,
    EXTI15_10_IRQn,
    EXTI15_10_IRQn
};


void exti_init(GPIO_Port_t gpio, GPIO_Pin_t pin, TRIG_Type_t trig) {
    uint8_t exticr_temp = pin / 4U;
    uint8_t exticr_shift = (pin % 4U) * 4U;
    uint32_t exticr_mask = (0xFU << exticr_shift);

    AFIO -> EXTICR[exticr_temp] &= ~exticr_mask;
    AFIO -> EXTICR[exticr_temp] |= exti_config[pin][gpio];
    EXTI -> IMR |= interrupt_mask[pin];
    switch (trig) {
        case RISE_TRIG: 
            EXTI -> FTSR &= ~(fall_trig_select[pin]);
            EXTI -> RTSR |= rise_trig_select[pin];
            break;
        case FALL_TRIG:
            EXTI -> RTSR &= ~(rise_trig_select[pin]);
            EXTI -> FTSR |= fall_trig_select[pin];
            break;
    }
    EXTI -> PR = pending_register[pin];
    NVIC_EnableIRQ(enable_irq[pin]);
}

void exti_irqhandler(GPIO_Pin_t pin) {
    if (EXTI -> PR & pending_register[pin]) {
        EXTI -> PR = pending_register[pin];
        // Indicate CPU is executing the interrupt handler
        // Write your interrupt code here
        // Turn OFF RED LED
        gpio_write(GPIOA, GPIO_PIN_7, GPIO_LOW);
        // Turn ON GREEN LED
        gpio_write(GPIOA, GPIO_PIN_6, GPIO_HIGH);
    }
}

void EXTI0_IRQHandler(void) {
    exti_irqhandler(GPIO_PIN_0);
}
void EXTI1_IRQHandler(void) {
    exti_irqhandler(GPIO_PIN_1);
}
void EXTI2_IRQHandler(void) {
    exti_irqhandler(GPIO_PIN_2);
}
void EXTI3_IRQHandler(void) {
    exti_irqhandler(GPIO_PIN_3);
}
void EXTI4_IRQHandler(void) {
    exti_irqhandler(GPIO_PIN_4);
}
void EXTI9_5_IRQHandler(void) {
    for (uint8_t i = 5U; i <=9; i++) {
        exti_irqhandler(i);
    }
}
void EXTI15_10_IRQHandler(void) {
    for (uint8_t i = 10U; i <=15; i++) {
        exti_irqhandler(i);
    }
}