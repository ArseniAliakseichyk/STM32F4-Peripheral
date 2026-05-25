#include "bsp_uart.h"

void BSP_UART_Init(void)
{
    /* Enable clocks */
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

    /* PA2 = USART2_TX (AF7) */
    LL_GPIO_SetPinMode(UART_PORT, UART_TX_PIN, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(UART_PORT, UART_TX_PIN, LL_GPIO_SPEED_FREQ_HIGH);
    LL_GPIO_SetPinOutputType(UART_PORT, UART_TX_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(UART_PORT, UART_TX_PIN, LL_GPIO_PULL_UP);
    LL_GPIO_SetAFPin_0_7(UART_PORT, UART_TX_PIN, LL_GPIO_AF_7);

    /* PA3 = USART2_RX (AF7) */
    LL_GPIO_SetPinMode(UART_PORT, UART_RX_PIN, LL_GPIO_MODE_ALTERNATE);
    LL_GPIO_SetPinSpeed(UART_PORT, UART_RX_PIN, LL_GPIO_SPEED_FREQ_HIGH);
    LL_GPIO_SetPinOutputType(UART_PORT, UART_RX_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(UART_PORT, UART_RX_PIN, LL_GPIO_PULL_UP);
    LL_GPIO_SetAFPin_0_7(UART_PORT, UART_RX_PIN, LL_GPIO_AF_7);

    /* Disable USART before configuration (required by RM0090) */
    LL_USART_Disable(UART_INSTANCE);

    /* Configure: 115200 baud, 8N1 */
    LL_USART_ConfigCharacter(UART_INSTANCE,
                             LL_USART_DATAWIDTH_8B,
                             LL_USART_PARITY_NONE,
                             LL_USART_STOPBITS_1);
    LL_USART_SetBaudRate(UART_INSTANCE, 42000000,
                         LL_USART_OVERSAMPLING_16, 115200);
    LL_USART_SetTransferDirection(UART_INSTANCE, LL_USART_DIRECTION_TX_RX);
    LL_USART_SetHWFlowCtrl(UART_INSTANCE, LL_USART_HWCONTROL_NONE);

    /* Enable USART */
    LL_USART_Enable(UART_INSTANCE);
}

void BSP_UART_SendChar(char c)
{
    while (!LL_USART_IsActiveFlag_TXE(UART_INSTANCE)) {
        /* Wait until TX data register is empty */
    }
    LL_USART_TransmitData8(UART_INSTANCE, (uint8_t)c);
}

void BSP_UART_SendString(const char *str)
{
    while (*str) {
        BSP_UART_SendChar(*str++);
    }
    /* Wait until last byte is fully shifted out */
    while (!LL_USART_IsActiveFlag_TC(UART_INSTANCE)) {
    }
}

/* Redirect printf() to USART2 */
int __io_putchar(int ch)
{
    BSP_UART_SendChar((char)ch);
    return ch;
}
