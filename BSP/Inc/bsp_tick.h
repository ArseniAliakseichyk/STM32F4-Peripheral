#ifndef BSP_TICK_H
#define BSP_TICK_H

#include "main.h"

/**
 * @brief  Blocking millisecond delay.
 *         Wraps LL_mDelay() from stm32f4xx_ll_utils.h.
 *         Works because CubeMX called LL_Init1msTick() in SystemClock_Config().
 */
void BSP_Delay(uint32_t delay_ms);

#endif /* BSP_TICK_H */
