#include "bsp_i2c.h"
#include "bsp_uart.h"
#include "bsp_tick.h"
#include <stdio.h>

void BSP_I2C_Init(void)
{
    /* Enable Clocks */
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_I2C1);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);

    /*
     * IMPORTANT: LL_GPIO_SetPinMode / SetPinSpeed / SetPinPull accept
     * ONLY ONE pin per call (they use POSITION_VAL internally).
     * Each pin MUST be configured individually.
     */

    /* PB6 — I2C1_SCL (AF4), Open-Drain, Pull-Up */
    LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_6, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_6, LL_GPIO_SPEED_FREQ_VERY_HIGH);
    LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_6, LL_GPIO_OUTPUT_OPENDRAIN);
    LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_6, LL_GPIO_PULL_UP);
    LL_GPIO_SetAFPin_0_7(GPIOB, LL_GPIO_PIN_6, LL_GPIO_AF_4);

    /* PB9 — I2C1_SDA (AF4), Open-Drain, Pull-Up */
    LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_9, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_9, LL_GPIO_SPEED_FREQ_VERY_HIGH);
    LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_9, LL_GPIO_OUTPUT_OPENDRAIN);
    LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_9, LL_GPIO_PULL_UP);
    LL_GPIO_SetAFPin_8_15(GPIOB, LL_GPIO_PIN_9, LL_GPIO_AF_4);

    /* Disable I2C1 prior to configuration */
    LL_I2C_Disable(I2C1);

    /* Configure I2C1: 100 kHz Standard Mode, APB1 = 42 MHz */
    LL_I2C_ConfigSpeed(I2C1, 42000000, 100000, LL_I2C_DUTYCYCLE_2);

    /* Enable I2C1 */
    LL_I2C_Enable(I2C1);
}

void BSP_I2C_Scan(void)
{
    char buf[64];
    BSP_UART_SendString("\r\n--- I2C1 Bus Scan ---\r\n");

    for (uint16_t i = 1; i < 128; i++) {
        uint8_t addr = (uint8_t)(i << 1);
        uint32_t timeout;

        /* Wait for bus free */
        timeout = 100000;
        while (LL_I2C_IsActiveFlag_BUSY(I2C1)) {
            if (--timeout == 0) break;
        }
        if (timeout == 0) {
            BSP_UART_SendString("I2C Bus STUCK (BUSY). Aborting scan.\r\n");
            break;
        }

        /* Generate START */
        LL_I2C_GenerateStartCondition(I2C1);
        timeout = 100000;
        while (!LL_I2C_IsActiveFlag_SB(I2C1)) {
            if (--timeout == 0) break;
        }
        if (timeout == 0) {
            continue;
        }

        /* Send address */
        LL_I2C_TransmitData8(I2C1, addr);

        /* Wait for ACK (ADDR) or NACK (AF) */
        timeout = 100000;
        while (!LL_I2C_IsActiveFlag_ADDR(I2C1) && !LL_I2C_IsActiveFlag_AF(I2C1)) {
            if (--timeout == 0) break;
        }

        if (LL_I2C_IsActiveFlag_ADDR(I2C1)) {
            LL_I2C_ClearFlag_ADDR(I2C1);
            LL_I2C_GenerateStopCondition(I2C1);
            snprintf(buf, sizeof(buf), "  Found: 0x%02X (7-bit) = 0x%02X (8-bit)\r\n", i, addr);
            BSP_UART_SendString(buf);
        } else {
            LL_I2C_ClearFlag_AF(I2C1);
            LL_I2C_GenerateStopCondition(I2C1);
        }

        BSP_Delay(2);
    }
    BSP_UART_SendString("--- Scan Complete ---\r\n\r\n");
}

int8_t BSP_I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data)
{
    while (LL_I2C_IsActiveFlag_BUSY(I2C1)) {}

    LL_I2C_GenerateStartCondition(I2C1);
    while (!LL_I2C_IsActiveFlag_SB(I2C1)) {}

    LL_I2C_TransmitData8(I2C1, dev_addr & 0xFE);
    while (!LL_I2C_IsActiveFlag_ADDR(I2C1)) {}
    LL_I2C_ClearFlag_ADDR(I2C1);

    while (!LL_I2C_IsActiveFlag_TXE(I2C1)) {}
    LL_I2C_TransmitData8(I2C1, reg_addr);

    while (!LL_I2C_IsActiveFlag_TXE(I2C1)) {}
    LL_I2C_TransmitData8(I2C1, data);

    while (!LL_I2C_IsActiveFlag_BTF(I2C1)) {}
    LL_I2C_GenerateStopCondition(I2C1);

    return 0;
}

int8_t BSP_I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data)
{
    while (LL_I2C_IsActiveFlag_BUSY(I2C1)) {}

    LL_I2C_GenerateStartCondition(I2C1);
    while (!LL_I2C_IsActiveFlag_SB(I2C1)) {}

    LL_I2C_TransmitData8(I2C1, dev_addr & 0xFE);
    while (!LL_I2C_IsActiveFlag_ADDR(I2C1)) {}
    LL_I2C_ClearFlag_ADDR(I2C1);

    while (!LL_I2C_IsActiveFlag_TXE(I2C1)) {}
    LL_I2C_TransmitData8(I2C1, reg_addr);
    while (!LL_I2C_IsActiveFlag_BTF(I2C1)) {}

    /* RE-START */
    LL_I2C_GenerateStartCondition(I2C1);
    while (!LL_I2C_IsActiveFlag_SB(I2C1)) {}

    LL_I2C_TransmitData8(I2C1, dev_addr | 0x01);
    while (!LL_I2C_IsActiveFlag_ADDR(I2C1)) {}

    /* For single-byte read: NACK + STOP before clearing ADDR (per RM0090) */
    LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_NACK);
    LL_I2C_ClearFlag_ADDR(I2C1);
    LL_I2C_GenerateStopCondition(I2C1);

    while (!LL_I2C_IsActiveFlag_RXNE(I2C1)) {}
    *data = LL_I2C_ReceiveData8(I2C1);

    /* Re-enable ACK for next transfer */
    LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_ACK);

    return 0;
}
