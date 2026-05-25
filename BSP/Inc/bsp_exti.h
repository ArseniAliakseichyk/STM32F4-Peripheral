#ifndef BSP_EXTI_H
#define BSP_EXTI_H

#include "main.h"

// Callback type for button interrupts
typedef void (*BSP_EXTI_Callback_t)(uint32_t exti_line);

void BSP_EXTI_Init(void);
void BSP_EXTI_SetCallback(BSP_EXTI_Callback_t callback);

// Called from stm32f4xx_it.c
void BSP_EXTI_IRQHandler(uint32_t exti_line);

#endif // BSP_EXTI_H
