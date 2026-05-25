#ifndef BSP_DAC_H
#define BSP_DAC_H

#include "main.h"

/**
 * @brief Initialize DAC Channel 1 (PA4)
 */
void BSP_DAC_Init(void);

/**
 * @brief Set raw DAC output value
 * @param value 12-bit value (0–4095)
 */
void BSP_DAC_SetValue(uint16_t value);

/**
 * @brief Set DAC output voltage in millivolts
 * @param mv Voltage in mV (0–3300)
 */
void BSP_DAC_SetVoltage_mV(uint16_t mv);

#endif /* BSP_DAC_H */
