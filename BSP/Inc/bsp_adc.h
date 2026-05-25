#ifndef BSP_ADC_H
#define BSP_ADC_H

#include "main.h"

/**
 * @brief Initialize ADC1 for internal temperature sensor (channel 16)
 */
void BSP_ADC_Init(void);

/**
 * @brief Read raw ADC value from a channel (single conversion)
 * @param channel ADC channel number (e.g. LL_ADC_CHANNEL_16 for temp sensor)
 * @return 12-bit raw ADC value (0–4095)
 */
uint16_t BSP_ADC_ReadRaw(uint32_t channel);

/**
 * @brief Read internal temperature in degrees Celsius
 * @return Temperature in °C (integer)
 */
int16_t BSP_ADC_ReadTempC(void);

#endif /* BSP_ADC_H */
