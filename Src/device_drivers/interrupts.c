// #include "device_drivers/gpio.h"
// #include "device_headers/stm32f103xb.h"
// #include <device_drivers/interrupts.h>

// void exti_init(GPIO_TypeDef gpio, GPIO_Pin_t pin, TRIG_Type_t trig) {
//     switch (gpio) {
//         case GPIOA:
//             switch (pin) {
//                 case GPIO_PIN_0:
//                     AFIO ->EXTICR[1] = AFIO_EXTICR1_EXTI0_PA;
//                     EXTI ->IMR = EXTI_IMR_MR0;
//                     break;
//                 case GPIO_PIN_1:
//                     AFIO ->EXTICR[1] = AFIO_EXTICR1_EXTI1_PA;
//                     EXTI ->IMR = EXTI_IMR_MR1;
//                     break;
//                 case GPIO_PIN_2:
//                     AFIO ->EXTICR[1] = AFIO_EXTICR1_EXTI2_PA;
//                     EXTI ->IMR = EXTI_IMR_MR2;
//                     break;
//                 case GPIO_PIN_3:
//                     AFIO ->EXTICR[2] = AFIO_EXTICR1_EXTI3_PA;
//                     EXTI ->IMR = EXTI_IMR_MR3;
//                     break;
//                 case GPIO_PIN_4:
//                     AFIO ->EXTICR[2] = AFIO_EXTICR2_EXTI4_PA;
//                     EXTI ->IMR = EXTI_IMR_MR4;
//                     break;
//                 case GPIO_PIN_5:
//                     AFIO ->EXTICR[2] = AFIO_EXTICR2_EXTI5_PA;
//                     EXTI ->IMR = EXTI_IMR_MR5;
//                     break;
//                 case GPIO_PIN_6:
//                     AFIO ->EXTICR[2] = AFIO_EXTICR2_EXTI6_PA;
//                     EXTI ->IMR = EXTI_IMR_MR6;
//                     break;
//                 case GPIO_PIN_7:
//                     AFIO ->EXTICR[2] = AFIO_EXTICR2_EXTI7_PA;
//                     EXTI ->IMR = EXTI_IMR_MR7;
//                     break;
//                 case GPIO_PIN_8:
//                     AFIO ->EXTICR[3] = AFIO_EXTICR3_EXTI8_PA;
//                     EXTI ->IMR = EXTI_IMR_MR8;
//                     break;
//                 case GPIO_PIN_9:
//                     AFIO ->EXTICR[3] = AFIO_EXTICR3_EXTI9_PA;
//                     EXTI ->IMR = EXTI_IMR_MR9;
//                     break;
//                 case GPIO_PIN_10:
//                     AFIO ->EXTICR[3] = AFIO_EXTICR3_EXTI10_PA;
//                     EXTI ->IMR = EXTI_IMR_MR10;
//                     break;
//                 case GPIO_PIN_11:
//                     AFIO ->EXTICR[3] = AFIO_EXTICR3_EXTI11_PA;
//                     EXTI ->IMR = EXTI_IMR_MR11;
//                     break;
//                 case GPIO_PIN_12:
//                     AFIO ->EXTICR[4] = AFIO_EXTICR4_EXTI12_PA;
//                     EXTI ->IMR = EXTI_IMR_MR12;
//                     break;
//                 case GPIO_PIN_15:
//                     AFIO ->EXTICR[4] = AFIO_EXTICR4_EXTI15_PA;
//                     EXTI ->IMR = EXTI_IMR_MR15;
//                     break;                                                                                                                                                                                                                                                        
//             }
//             break;
//         case GPIOB:
           
//             break;
//         case GPIOC:
          
//             break;
//     } 
// }