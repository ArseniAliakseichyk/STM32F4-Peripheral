#include "bsp_lcd.h"
#include "bsp_tick.h"
#include <stdio.h>
#include <stdarg.h>

/* HD44780 LCD Pins on GPIOE (GL Extension Board) */
#define LCD_PORT GPIOE
#define LCD_RS   LL_GPIO_PIN_7
#define LCD_RW   LL_GPIO_PIN_10
#define LCD_EN   LL_GPIO_PIN_11
#define LCD_D4   LL_GPIO_PIN_12
#define LCD_D5   LL_GPIO_PIN_13
#define LCD_D6   LL_GPIO_PIN_14
#define LCD_D7   LL_GPIO_PIN_15

static void LCD_PulseEnable(void)
{
    LL_GPIO_SetOutputPin(LCD_PORT, LCD_EN);
    BSP_Delay(1);
    LL_GPIO_ResetOutputPin(LCD_PORT, LCD_EN);
    BSP_Delay(1);
}

static void LCD_WriteNibble(uint8_t nibble)
{
    LL_GPIO_ResetOutputPin(LCD_PORT, LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7);

    if (nibble & 0x01) LL_GPIO_SetOutputPin(LCD_PORT, LCD_D4);
    if (nibble & 0x02) LL_GPIO_SetOutputPin(LCD_PORT, LCD_D5);
    if (nibble & 0x04) LL_GPIO_SetOutputPin(LCD_PORT, LCD_D6);
    if (nibble & 0x08) LL_GPIO_SetOutputPin(LCD_PORT, LCD_D7);

    LCD_PulseEnable();
}

static void LCD_SendByte(uint8_t rs, uint8_t data)
{
    if (rs) {
        LL_GPIO_SetOutputPin(LCD_PORT, LCD_RS);
    } else {
        LL_GPIO_ResetOutputPin(LCD_PORT, LCD_RS);
    }
    LL_GPIO_ResetOutputPin(LCD_PORT, LCD_RW);

    LCD_WriteNibble(data >> 4);
    LCD_WriteNibble(data & 0x0F);
}

static void LCD_Cmd(uint8_t cmd)
{
    LCD_SendByte(0, cmd);
    BSP_Delay(2);
}

static void LCD_Data(uint8_t ch)
{
    LCD_SendByte(1, ch);
    BSP_Delay(1);
}

void BSP_LCD_Init(void)
{
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOE);

    /* Configure all LCD pins as push-pull outputs */
    uint32_t pins[] = {LCD_RS, LCD_RW, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7};
    for (int i = 0; i < 7; i++) {
        LL_GPIO_SetPinMode(LCD_PORT, pins[i], LL_GPIO_MODE_OUTPUT);
        LL_GPIO_SetPinOutputType(LCD_PORT, pins[i], LL_GPIO_OUTPUT_PUSHPULL);
        LL_GPIO_SetPinSpeed(LCD_PORT, pins[i], LL_GPIO_SPEED_FREQ_LOW);
        LL_GPIO_SetPinPull(LCD_PORT, pins[i], LL_GPIO_PULL_NO);
    }

    LL_GPIO_ResetOutputPin(LCD_PORT,
        LCD_RS | LCD_RW | LCD_EN | LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7);

    BSP_Delay(50); /* Wait for LCD power-on (HD44780 needs > 40 ms) */

    /* HD44780 4-bit init sequence (datasheet Figure 24) */
    LL_GPIO_ResetOutputPin(LCD_PORT, LCD_RS | LCD_RW);

    LCD_WriteNibble(0x03);
    BSP_Delay(5);
    LCD_WriteNibble(0x03);
    BSP_Delay(1);
    LCD_WriteNibble(0x03);
    BSP_Delay(1);
    LCD_WriteNibble(0x02); /* Switch to 4-bit mode */
    BSP_Delay(1);

    LCD_Cmd(0x28); /* 4-bit, 2 lines, 5x8 font */
    LCD_Cmd(0x0C); /* Display ON, cursor OFF */
    LCD_Cmd(0x06); /* Entry mode: increment */
    LCD_Cmd(0x01); /* Clear display */
    BSP_Delay(2);
}

void BSP_LCD_Clear(void)
{
    LCD_Cmd(0x01);
    BSP_Delay(2);
}

void BSP_LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Cmd(addr);
}

void BSP_LCD_Print(const char *str)
{
    while (*str) {
        LCD_Data((uint8_t)*str++);
    }
}

void BSP_LCD_Printf(const char *fmt, ...)
{
    char buf[17];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    BSP_LCD_Print(buf);
}
