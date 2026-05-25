#include "bsp_exti.h"
#include <stddef.h>

static BSP_EXTI_Callback_t exti_callback = NULL;

void BSP_EXTI_Init(void)
{
    /* SYSCFG clock needed for EXTI line mapping */
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);

    /* Discovery User Button (PA0) -> EXTI0, rising edge (active high) */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTA, LL_SYSCFG_EXTI_LINE0);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_0);
    LL_EXTI_EnableRisingTrig_0_31(LL_EXTI_LINE_0);

    /* SW1 (PC11) -> EXTI11, falling edge (active low, pull-up) */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTC, LL_SYSCFG_EXTI_LINE11);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_11);
    LL_EXTI_EnableFallingTrig_0_31(LL_EXTI_LINE_11);

    /* SW2 (PA15) -> EXTI15 */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTA, LL_SYSCFG_EXTI_LINE15);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_15);
    LL_EXTI_EnableFallingTrig_0_31(LL_EXTI_LINE_15);

    /* SW3 (PC9) -> EXTI9 */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTC, LL_SYSCFG_EXTI_LINE9);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_9);
    LL_EXTI_EnableFallingTrig_0_31(LL_EXTI_LINE_9);

    /* SW4 (PC6) -> EXTI6 */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTC, LL_SYSCFG_EXTI_LINE6);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_6);
    LL_EXTI_EnableFallingTrig_0_31(LL_EXTI_LINE_6);

    /* SW5 (PC8) -> EXTI8 */
    LL_SYSCFG_SetEXTISource(LL_SYSCFG_EXTI_PORTC, LL_SYSCFG_EXTI_LINE8);
    LL_EXTI_EnableIT_0_31(LL_EXTI_LINE_8);
    LL_EXTI_EnableFallingTrig_0_31(LL_EXTI_LINE_8);

    /* NVIC configuration */
    NVIC_SetPriority(EXTI0_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 5, 0));
    NVIC_EnableIRQ(EXTI0_IRQn);

    NVIC_SetPriority(EXTI9_5_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 5, 0));
    NVIC_EnableIRQ(EXTI9_5_IRQn);

    NVIC_SetPriority(EXTI15_10_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 5, 0));
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void BSP_EXTI_SetCallback(BSP_EXTI_Callback_t callback)
{
    exti_callback = callback;
}

void BSP_EXTI_IRQHandler(uint32_t exti_line)
{
    if (exti_callback != NULL) {
        exti_callback(exti_line);
    }
}
