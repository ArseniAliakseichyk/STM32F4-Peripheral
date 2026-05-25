#include "bsp_tim.h"

void BSP_PWM_Init(uint32_t freq_hz) {
    /* Enable clocks */
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM1);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOE);

    /* GPIO configuration for TIM1 CH1 (PE9) */
    LL_GPIO_SetPinMode(PWM_PORT, PWM_PIN, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(PWM_PORT, PWM_PIN, LL_GPIO_SPEED_FREQ_HIGH);
    LL_GPIO_SetPinOutputType(PWM_PORT, PWM_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(PWM_PORT, PWM_PIN, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_8_15(PWM_PORT, PWM_PIN, LL_GPIO_AF_1); // AF1 = TIM1_CH1

    /* Timer configuration */
    // TIM1 is on APB2. SystemCoreClock is 168MHz. APB2 is 84MHz.
    // If APB prescaler != 1, timer clock = APB_CLK * 2 = 168 MHz.
    uint32_t timer_clk = 168000000;
    
    // We set ARR to 1000 for 0-100% duty mapping
    uint32_t arr = 1000;
    uint32_t psc = (timer_clk / (freq_hz * arr)) - 1;

    LL_TIM_SetPrescaler(PWM_TIM, psc);
    LL_TIM_SetAutoReload(PWM_TIM, arr - 1);
    LL_TIM_SetCounterMode(PWM_TIM, LL_TIM_COUNTERMODE_UP);

    /* PWM channel configuration */
    LL_TIM_OC_SetMode(PWM_TIM, PWM_CH, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareCH1(PWM_TIM, 0); // Start at 0% duty

    // Enable output
    LL_TIM_CC_EnableChannel(PWM_TIM, PWM_CH);
    LL_TIM_EnableAllOutputs(PWM_TIM); // Required for advanced timers like TIM1
    LL_TIM_EnableCounter(PWM_TIM);
}

void BSP_PWM_SetDuty(uint8_t percent) {
    if (percent > 100) percent = 100;
    
    uint32_t arr = LL_TIM_GetAutoReload(PWM_TIM) + 1;
    uint32_t ccr = (percent * arr) / 100;
    
    LL_TIM_OC_SetCompareCH1(PWM_TIM, ccr);
}
