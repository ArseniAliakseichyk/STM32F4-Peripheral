#include "bsp_spi.h"

/* SPI1 Pins: PA5(SCK), PA6(MISO), PA7(MOSI), PE3(CS) */

static void CS_Enable(void)
{
    LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_3);
    for (volatile int i = 0; i < 50; i++) {} /* CS setup time */
}

static void CS_Disable(void)
{
    for (volatile int i = 0; i < 50; i++) {} /* CS hold time */
    LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_3);
    for (volatile int i = 0; i < 50; i++) {} /* Inter-transfer gap */
}

void BSP_SPI_Init(void)
{
    /* Enable Clocks */
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SPI1);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOE);

    /* CS Pin (PE3) — software chip select, push-pull output */
    LL_GPIO_SetPinMode(GPIOE, LL_GPIO_PIN_3, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinSpeed(GPIOE, LL_GPIO_PIN_3, LL_GPIO_SPEED_FREQ_HIGH);
    LL_GPIO_SetPinOutputType(GPIOE, LL_GPIO_PIN_3, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOE, LL_GPIO_PIN_3, LL_GPIO_PULL_NO);
    CS_Disable(); /* CS high = deselected */

    /*
     * IMPORTANT: LL_GPIO_SetPinMode / SetPinSpeed / SetPinPull use
     * POSITION_VAL(Pin) internally — they accept ONLY ONE pin per call.
     * Passing a bitmask (PIN_5|PIN_6|PIN_7) only configures the LOWEST pin!
     * Each pin MUST be configured individually.
     */

    /* PA5 — SPI1_SCK (AF5) */
    LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_5, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(GPIOA, LL_GPIO_PIN_5, LL_GPIO_SPEED_FREQ_VERY_HIGH);
    LL_GPIO_SetPinOutputType(GPIOA, LL_GPIO_PIN_5, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOA, LL_GPIO_PIN_5, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOA, LL_GPIO_PIN_5, LL_GPIO_AF_5);

    /* PA6 — SPI1_MISO (AF5) */
    LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_6, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(GPIOA, LL_GPIO_PIN_6, LL_GPIO_SPEED_FREQ_VERY_HIGH);
    LL_GPIO_SetPinOutputType(GPIOA, LL_GPIO_PIN_6, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOA, LL_GPIO_PIN_6, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOA, LL_GPIO_PIN_6, LL_GPIO_AF_5);

    /* PA7 — SPI1_MOSI (AF5) */
    LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_7, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(GPIOA, LL_GPIO_PIN_7, LL_GPIO_SPEED_FREQ_VERY_HIGH);
    LL_GPIO_SetPinOutputType(GPIOA, LL_GPIO_PIN_7, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOA, LL_GPIO_PIN_7, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOA, LL_GPIO_PIN_7, LL_GPIO_AF_5);

    /*
     * SPI1 configuration: Master, Mode 3 (CPOL=1, CPHA=1), 8-bit, MSB first
     * LIS3DSH datasheet: supports SPI Mode 3 (clock idle high, sample on 2nd edge)
     * SPI1 is on APB2 = 84 MHz. Prescaler /16 → 5.25 MHz (LIS3DSH max is 10 MHz)
     */
    LL_SPI_Disable(SPI1);
    LL_SPI_SetMode(SPI1, LL_SPI_MODE_MASTER);
    LL_SPI_SetTransferDirection(SPI1, LL_SPI_FULL_DUPLEX);
    LL_SPI_SetDataWidth(SPI1, LL_SPI_DATAWIDTH_8BIT);
    LL_SPI_SetClockPolarity(SPI1, LL_SPI_POLARITY_HIGH);   /* CPOL = 1 */
    LL_SPI_SetClockPhase(SPI1, LL_SPI_PHASE_2EDGE);        /* CPHA = 1 */
    LL_SPI_SetNSSMode(SPI1, LL_SPI_NSS_SOFT);
    LL_SPI_SetBaudRatePrescaler(SPI1, LL_SPI_BAUDRATEPRESCALER_DIV16);
    LL_SPI_SetTransferBitOrder(SPI1, LL_SPI_MSB_FIRST);
    LL_SPI_DisableCRC(SPI1);

    /* Enable SPI1 */
    LL_SPI_Enable(SPI1);
}

uint8_t BSP_SPI_TransmitReceive(uint8_t tx_data)
{
    /* Wait until TX buffer is empty */
    while (!LL_SPI_IsActiveFlag_TXE(SPI1)) {}
    LL_SPI_TransmitData8(SPI1, tx_data);

    /* Wait until RX buffer is not empty */
    while (!LL_SPI_IsActiveFlag_RXNE(SPI1)) {}
    return LL_SPI_ReceiveData8(SPI1);
}

static void Accel_WriteReg(uint8_t reg, uint8_t data)
{
    CS_Enable();
    BSP_SPI_TransmitReceive(reg & 0x7F); /* MSB = 0 for write */
    BSP_SPI_TransmitReceive(data);
    CS_Disable();
}

static uint8_t Accel_ReadReg(uint8_t reg)
{
    uint8_t val;
    CS_Enable();
    BSP_SPI_TransmitReceive(reg | 0x80); /* MSB = 1 for read */
    val = BSP_SPI_TransmitReceive(0xFF); /* Dummy byte to clock out data */
    CS_Disable();
    return val;
}

void BSP_Accel_Init(void)
{
    /* CTRL_REG4 (0x20): 0x67 = ODR=100Hz, BDU=0, Z_en=1, Y_en=1, X_en=1 */
    Accel_WriteReg(LIS3DSH_CTRL_REG4_ADDR, 0x67);
}

uint8_t BSP_Accel_ReadWhoAmI(void)
{
    return Accel_ReadReg(LIS3DSH_WHO_AM_I_ADDR);
}

void BSP_Accel_ReadXYZ(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t xl, xh, yl, yh, zl, zh;

    xl = Accel_ReadReg(LIS3DSH_OUT_X_L_ADDR);
    xh = Accel_ReadReg(LIS3DSH_OUT_X_H_ADDR);
    yl = Accel_ReadReg(LIS3DSH_OUT_Y_L_ADDR);
    yh = Accel_ReadReg(LIS3DSH_OUT_Y_H_ADDR);
    zl = Accel_ReadReg(LIS3DSH_OUT_Z_L_ADDR);
    zh = Accel_ReadReg(LIS3DSH_OUT_Z_H_ADDR);

    *x = (int16_t)((xh << 8) | xl);
    *y = (int16_t)((yh << 8) | yl);
    *z = (int16_t)((zh << 8) | zl);
}
