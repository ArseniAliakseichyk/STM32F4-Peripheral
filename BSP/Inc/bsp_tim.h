#ifndef BSP_TIM_H
#define BSP_TIM_H

#include "main.h"

// Backlight PWM on PE9
#define PWM_PIN           LL_GPIO_PIN_9
#define PWM_PORT          GPIOE
#define PWM_TIM           TIM1
#define PWM_CH            LL_TIM_CHANNEL_CH1

void BSP_PWM_Init(uint32_t freq_hz);
void BSP_PWM_SetDuty(uint8_t percent);

#endif // BSP_TIM_H
