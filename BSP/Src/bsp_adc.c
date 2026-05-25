#include "bsp_adc.h"
#include "bsp_tick.h"

void BSP_ADC_Init(void)
{
    /* Enable ADC1 clock */
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_ADC1);

    /*
     * ADC clock = APB2 / prescaler.
     * APB2 = 84 MHz. Max ADC clock = 36 MHz (RM0090).
     * /4 = 21 MHz — safe.
     */
    LL_ADC_SetCommonClock(__LL_ADC_COMMON_INSTANCE(ADC1),
                          LL_ADC_CLOCK_SYNC_PCLK_DIV4);

    /* Enable internal path to temperature sensor */
    LL_ADC_SetCommonPathInternalCh(__LL_ADC_COMMON_INSTANCE(ADC1),
                                   LL_ADC_PATH_INTERNAL_TEMPSENSOR);

    /* ADC1: 12-bit, right-aligned, scan disabled (1 channel) */
    LL_ADC_SetResolution(ADC1, LL_ADC_RESOLUTION_12B);
    LL_ADC_SetDataAlignment(ADC1, LL_ADC_DATA_ALIGN_RIGHT);
    LL_ADC_SetSequencersScanMode(ADC1, LL_ADC_SEQ_SCAN_DISABLE);

    /* Regular group: software trigger, single conversion */
    LL_ADC_REG_SetTriggerSource(ADC1, LL_ADC_REG_TRIG_SOFTWARE);
    LL_ADC_REG_SetContinuousMode(ADC1, LL_ADC_REG_CONV_SINGLE);
    LL_ADC_REG_SetSequencerLength(ADC1, LL_ADC_REG_SEQ_SCAN_DISABLE);

    /* Temp sensor channel on Rank 1, max sample time (480 cycles per DS) */
    LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_1,
                                 LL_ADC_CHANNEL_TEMPSENSOR);
    LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_TEMPSENSOR,
                                  LL_ADC_SAMPLINGTIME_480CYCLES);

    /* Enable ADC1 */
    LL_ADC_Enable(ADC1);

    /* Stabilization delay */
    BSP_Delay(1);
}

uint16_t BSP_ADC_ReadRaw(uint32_t channel)
{
    LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_1, channel);
    LL_ADC_REG_StartConversionSWStart(ADC1);

    while (!LL_ADC_IsActiveFlag_EOCS(ADC1)) {}
    LL_ADC_ClearFlag_EOCS(ADC1);

    return LL_ADC_REG_ReadConversionData12(ADC1);
}

int16_t BSP_ADC_ReadTempC(void)
{
    uint16_t raw = BSP_ADC_ReadRaw(LL_ADC_CHANNEL_TEMPSENSOR);

    /*
     * Factory calibration (RM0090 Table 82):
     *   TS_CAL1 at 30°C,  Vref = 3.3V → address 0x1FFF7A2C
     *   TS_CAL2 at 110°C, Vref = 3.3V → address 0x1FFF7A2E
     *
     * STM32F4-Discovery board VDD = 3.0V (LDO U3 = LD3985M30R).
     * Calibration was done at 3.3V, so we must scale:
     *   raw_corrected = raw * Vref_board / Vref_cal = raw * 3000 / 3300
     *
     * T(°C) = (raw_corrected - CAL1) * (110 - 30) / (CAL2 - CAL1) + 30
     */
    uint16_t cal1 = *((uint16_t *)0x1FFF7A2C);
    uint16_t cal2 = *((uint16_t *)0x1FFF7A2E);

    int32_t raw_corrected = (int32_t)raw * 3000 / 3300;
    int32_t temp = (raw_corrected - (int32_t)cal1) * 80 / ((int32_t)cal2 - (int32_t)cal1) + 30;

    return (int16_t)temp;
}
