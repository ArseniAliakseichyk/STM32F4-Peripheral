#ifndef BSP_UART_H
#define BSP_UART_H

#include "main.h"

// USART2
#define UART_TX_PIN      LL_GPIO_PIN_2
#define UART_RX_PIN      LL_GPIO_PIN_3
#define UART_PORT        GPIOA
#define UART_INSTANCE    USART2

void BSP_UART_Init(void);
void BSP_UART_SendChar(char c);
void BSP_UART_SendString(const char *str);

#endif // BSP_UART_H
