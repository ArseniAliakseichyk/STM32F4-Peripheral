#include "bsp_tick.h"

void BSP_Delay(uint32_t delay_ms)
{
    /* LL_mDelay uses SysTick COUNTFLAG polling — no interrupt needed.
       SysTick was configured by LL_Init1msTick(168000000) in SystemClock_Config(). */
    LL_mDelay(delay_ms);
}
