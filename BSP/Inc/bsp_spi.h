#ifndef BSP_SPI_H
#define BSP_SPI_H

#include "main.h"

/* LIS3DSH Accelerometer Registers */
#define LIS3DSH_WHO_AM_I_ADDR 0x0F
#define LIS3DSH_CTRL_REG4_ADDR 0x20
#define LIS3DSH_OUT_X_L_ADDR 0x28
#define LIS3DSH_OUT_X_H_ADDR 0x29
#define LIS3DSH_OUT_Y_L_ADDR 0x2A
#define LIS3DSH_OUT_Y_H_ADDR 0x2B
#define LIS3DSH_OUT_Z_L_ADDR 0x2C
#define LIS3DSH_OUT_Z_H_ADDR 0x2D

/**
 * @brief Initialize SPI1 and CS pin for LIS3DSH
 */
void BSP_SPI_Init(void);

/**
 * @brief Transmit and receive 1 byte over SPI
 * @param tx_data Byte to send
 * @return Received byte
 */
uint8_t BSP_SPI_TransmitReceive(uint8_t tx_data);

/**
 * @brief Initialize the LIS3DSH accelerometer
 */
void BSP_Accel_Init(void);

/**
 * @brief Read the WHO_AM_I register (should return 0x3F)
 * @return Register value
 */
uint8_t BSP_Accel_ReadWhoAmI(void);

/**
 * @brief Read X, Y, Z acceleration data
 * @param x Pointer to store X axis data
 * @param y Pointer to store Y axis data
 * @param z Pointer to store Z axis data
 */
void BSP_Accel_ReadXYZ(int16_t *x, int16_t *y, int16_t *z);

#endif /* BSP_SPI_H */
