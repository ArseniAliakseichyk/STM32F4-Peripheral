#ifndef BSP_I2C_H
#define BSP_I2C_H

#include "main.h"

/* CS43L22 Audio DAC I2C Address (8-bit address) */
#define CS43L22_I2C_ADDR 0x94

/* CS43L22 Registers */
#define CS43L22_REG_ID 0x01

/**
 * @brief Initialize I2C1
 */
void BSP_I2C_Init(void);

/**
 * @brief Scan the I2C bus and print found addresses to UART
 */
void BSP_I2C_Scan(void);

/**
 * @brief Write data to an I2C device register
 * @param dev_addr 8-bit I2C device address
 * @param reg_addr Register address to write
 * @param data Byte to write
 * @return 0 on success, -1 on error
 */
int8_t BSP_I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);

/**
 * @brief Read data from an I2C device register
 * @param dev_addr 8-bit I2C device address
 * @param reg_addr Register address to read
 * @param data Pointer to store read byte
 * @return 0 on success, -1 on error
 */
int8_t BSP_I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data);

#endif /* BSP_I2C_H */
