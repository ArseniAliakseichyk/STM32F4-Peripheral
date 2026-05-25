#include "bsp_dac.h"

void BSP_DAC_Init(void)
{
    /* Enable DAC clock */
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_DAC1);

    /* Enable GPIOA clock (PA4 = DAC1_OUT1) */
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

    /* PA4 must be set to Analog mode for DAC output */
    LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_4, LL_GPIO_MODE_ANALOG);

    /* DAC Channel 1: no trigger (free-running), output buffer enabled */
    LL_DAC_SetTriggerSource(DAC1, LL_DAC_CHANNEL_1, LL_DAC_TRIG_SOFTWARE);
    LL_DAC_DisableTrigger(DAC1, LL_DAC_CHANNEL_1);
    LL_DAC_SetOutputBuffer(DAC1, LL_DAC_CHANNEL_1, LL_DAC_OUTPUT_BUFFER_ENABLE);

    /* Enable DAC Channel 1 */
    LL_DAC_Enable(DAC1, LL_DAC_CHANNEL_1);

    /* Default output: 0V */
    LL_DAC_ConvertData12RightAligned(DAC1, LL_DAC_CHANNEL_1, 0);
}

void BSP_DAC_SetValue(uint16_t value)
{
    if (value > 4095) value = 4095;
    LL_DAC_ConvertData12RightAligned(DAC1, LL_DAC_CHANNEL_1, value);
}

void BSP_DAC_SetVoltage_mV(uint16_t mv)
{
    if (mv > 3300) mv = 3300;
    /* DAC value = mv * 4095 / 3300 */
    uint32_t val = (uint32_t)mv * 4095 / 3300;
    LL_DAC_ConvertData12RightAligned(DAC1, LL_DAC_CHANNEL_1, val);
}
