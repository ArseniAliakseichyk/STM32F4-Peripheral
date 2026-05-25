#ifndef BSP_DMA_H
#define BSP_DMA_H

#include "main.h"

/**
 * @brief Initialize DMA1 Stream6 Channel4 for USART2_TX
 */
void BSP_DMA_UART_Init(void);

/**
 * @brief Send a buffer via USART2 using DMA (non-blocking)
 * @param data   Pointer to data buffer
 * @param length Number of bytes to send
 * @note  Waits for previous DMA transfer to complete before starting new one
 */
void BSP_DMA_UART_Send(const uint8_t *data, uint16_t length);

/**
 * @brief Send a string via USART2 using DMA (non-blocking)
 * @param str  Null-terminated string
 */
void BSP_DMA_UART_SendString(const char *str);

/**
 * @brief Check if DMA transfer is still in progress
 * @return 1 if busy, 0 if idle
 */
uint8_t BSP_DMA_UART_IsBusy(void);

#endif /* BSP_DMA_H */
