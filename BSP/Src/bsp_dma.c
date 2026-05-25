#include "bsp_dma.h"
#include <string.h>

/*
 * USART2_TX DMA mapping (RM0090 Table 42):
 *   DMA1, Stream 6, Channel 4
 *
 * Direction: Memory → Peripheral (RAM → USART2->DR)
 * Memory increment: YES (walk through the buffer)
 * Peripheral increment: NO  (always write to same DR register)
 * Data size: byte (8 bit)
 */

void BSP_DMA_UART_Init(void)
{
    /* Enable DMA1 clock */
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);

    /* Make sure stream is disabled before configuration */
    LL_DMA_DisableStream(DMA1, LL_DMA_STREAM_6);
    while (LL_DMA_IsEnabledStream(DMA1, LL_DMA_STREAM_6)) {}

    /* Select Channel 4 for USART2_TX */
    LL_DMA_SetChannelSelection(DMA1, LL_DMA_STREAM_6, LL_DMA_CHANNEL_4);

    /* Direction: Memory to Peripheral */
    LL_DMA_SetDataTransferDirection(DMA1, LL_DMA_STREAM_6,
                                    LL_DMA_DIRECTION_MEMORY_TO_PERIPH);

    /* Priority: Medium */
    LL_DMA_SetStreamPriorityLevel(DMA1, LL_DMA_STREAM_6, LL_DMA_PRIORITY_MEDIUM);

    /* Memory: increment after each byte */
    LL_DMA_SetMemoryIncMode(DMA1, LL_DMA_STREAM_6, LL_DMA_MEMORY_INCREMENT);

    /* Peripheral: no increment (always USART2->DR) */
    LL_DMA_SetPeriphIncMode(DMA1, LL_DMA_STREAM_6, LL_DMA_PERIPH_NOINCREMENT);

    /* Data sizes: byte */
    LL_DMA_SetMemorySize(DMA1, LL_DMA_STREAM_6, LL_DMA_MDATAALIGN_BYTE);
    LL_DMA_SetPeriphSize(DMA1, LL_DMA_STREAM_6, LL_DMA_PDATAALIGN_BYTE);

    /* Single transfer, no circular, no FIFO */
    LL_DMA_SetMode(DMA1, LL_DMA_STREAM_6, LL_DMA_MODE_NORMAL);
    LL_DMA_DisableFifoMode(DMA1, LL_DMA_STREAM_6);

    /* Set peripheral address to USART2 Data Register */
    LL_DMA_SetPeriphAddress(DMA1, LL_DMA_STREAM_6,
                            LL_USART_DMA_GetRegAddr(USART2));

    /* Enable USART2 DMA TX request */
    LL_USART_EnableDMAReq_TX(USART2);
}

void BSP_DMA_UART_Send(const uint8_t *data, uint16_t length)
{
    if (length == 0) return;

    /* Wait for any previous DMA transfer to finish */
    while (LL_DMA_IsEnabledStream(DMA1, LL_DMA_STREAM_6)) {}

    /* Clear all Stream 6 flags (TC6, HT6, TE6, DME6, FE6) */
    LL_DMA_ClearFlag_TC6(DMA1);
    LL_DMA_ClearFlag_HT6(DMA1);
    LL_DMA_ClearFlag_TE6(DMA1);
    LL_DMA_ClearFlag_DME6(DMA1);
    LL_DMA_ClearFlag_FE6(DMA1);

    /* Set source address (RAM buffer) */
    LL_DMA_SetMemoryAddress(DMA1, LL_DMA_STREAM_6, (uint32_t)data);

    /* Set number of bytes to transfer */
    LL_DMA_SetDataLength(DMA1, LL_DMA_STREAM_6, length);

    /* Start DMA transfer */
    LL_DMA_EnableStream(DMA1, LL_DMA_STREAM_6);
}

void BSP_DMA_UART_SendString(const char *str)
{
    BSP_DMA_UART_Send((const uint8_t *)str, (uint16_t)strlen(str));
}

uint8_t BSP_DMA_UART_IsBusy(void)
{
    return LL_DMA_IsEnabledStream(DMA1, LL_DMA_STREAM_6) ? 1 : 0;
}
