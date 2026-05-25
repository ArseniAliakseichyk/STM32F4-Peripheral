#ifndef BSP_LCD_H
#define BSP_LCD_H

#include "main.h"

void BSP_LCD_Init(void);
void BSP_LCD_Clear(void);
void BSP_LCD_SetCursor(uint8_t row, uint8_t col);
void BSP_LCD_Print(const char *str);
void BSP_LCD_Printf(const char *fmt, ...);

#endif // BSP_LCD_H
