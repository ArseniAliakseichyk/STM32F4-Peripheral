/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bsp_tick.h"
#include <stdio.h>
#include "bsp_gpio.h"
#include "bsp_uart.h"
#include "bsp_exti.h"
#include "bsp_tim.h"
#include "bsp_lcd.h"
#include "bsp_spi.h"
#include "bsp_i2c.h"
#include "bsp_adc.h"
#include "bsp_dac.h"
#include "bsp_dma.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint8_t pwm_duty = 0;

void Button_Callback(uint32_t exti_line)
{

    if (exti_line == LL_EXTI_LINE_0) {
        /* User Button (blue, on Discovery board) */
        BSP_LED_Toggle(LED_RED_PIN);

        pwm_duty = (pwm_duty >= 100) ? 0 : (pwm_duty + 25);
        BSP_PWM_SetDuty(pwm_duty);

        BSP_LCD_SetCursor(1, 0);
        BSP_LCD_Printf("PWM: %3d%%       ", pwm_duty);

        BSP_UART_SendString("User Button -> PWM changed\r\n");

    } else if (exti_line == LL_EXTI_LINE_11) {
        /* SW1 (on GL Extension Board) */
        BSP_LED_Toggle(LED_ORANGE_PIN);
        BSP_UART_SendString("SW1 pressed\r\n");

    } else if (exti_line == LL_EXTI_LINE_9) {
        /* SW3 */
        BSP_LED_Toggle(LED_BLUE_PIN);
        BSP_UART_SendString("SW3 pressed\r\n");

    } else {
        /* SW2, SW4, SW5 */
        BSP_LED_Toggle(LED_GREEN_PIN);
        BSP_UART_SendString("SW pressed\r\n");
    }

    /* Debounce: eat bounces by delaying, then clear the flag again so it doesn't immediately re-trigger */
    BSP_Delay(100);
    LL_EXTI_ClearFlag_0_31(exti_line);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

  /* System interrupt init*/
  NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

  /* SysTick_IRQn interrupt configuration */
  NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),15, 0));

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  /* USER CODE BEGIN 2 */
  BSP_LED_Init();
  BSP_Button_Init();
  BSP_UART_Init();
  BSP_EXTI_Init();
  BSP_EXTI_SetCallback(Button_Callback);
  BSP_PWM_Init(1000);
  BSP_LCD_Init();
  BSP_SPI_Init();
  BSP_Accel_Init();
  BSP_I2C_Init();
  BSP_ADC_Init();
  BSP_DAC_Init();
  BSP_DMA_UART_Init();

  BSP_UART_SendString("\r\n=== STM32F4 Peripheral Firmware v1.0 ===\r\n");
  BSP_UART_SendString("SYSCLK: 168 MHz | USART2: 115200 baud\r\n");
  BSP_UART_SendString("PA2=TX  PA3=RX  (connect USB-UART adapter)\r\n");

  /* Run I2C Scanner to see what's on the bus */
  BSP_I2C_Scan();

  uint8_t accel_id = BSP_Accel_ReadWhoAmI();
  char buf[80];
  snprintf(buf, sizeof(buf), "LIS3DSH WHO_AM_I: 0x%02X (expect 0x3F)\r\n", accel_id);
  BSP_UART_SendString(buf);

  /* Set DAC output to 1.65V (half of Vref) — can be measured on PA4 */
  BSP_DAC_SetVoltage_mV(1650);
  BSP_UART_SendString("DAC1 CH1 (PA4): 1650 mV\r\n");

  /* Read initial temperature */
  int16_t temp = BSP_ADC_ReadTempC();
  snprintf(buf, sizeof(buf), "MCU Temp: %d C\r\n", temp);
  BSP_UART_SendString(buf);

  BSP_LCD_Clear();
  BSP_LCD_SetCursor(0, 0);
  BSP_LCD_Print("STM32F4 LL Demo");
  BSP_LCD_SetCursor(1, 0);
  BSP_LCD_Print("Starting...");

  BSP_PWM_SetDuty(50); /* Start with backlight at 50% so LCD is visible */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* Heartbeat: green LED blinks every 500 ms */
    BSP_LED_Toggle(LED_GREEN_PIN);

    /* Read accelerometer XYZ */
    int16_t x, y, z;
    BSP_Accel_ReadXYZ(&x, &y, &z);

    /* Read MCU temperature */
    int16_t temp = BSP_ADC_ReadTempC();

    /* LCD line 1: accel data */
    BSP_LCD_SetCursor(0, 0);
    BSP_LCD_Printf("X:%-5d Y:%-5d ", x, y);
    /* LCD line 2: temperature + Z */
    BSP_LCD_SetCursor(1, 0);
    BSP_LCD_Printf("T:%dC Z:%-5d   ", temp, z);

    /* UART debug output via DMA (non-blocking) */
    static char dma_buf[80];
    snprintf(dma_buf, sizeof(dma_buf), "XYZ:%6d %6d %6d  T:%dC\r\n", x, y, z, temp);
    BSP_DMA_UART_SendString(dma_buf);

    BSP_Delay(500);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  LL_FLASH_SetLatency(LL_FLASH_LATENCY_5);
  while(LL_FLASH_GetLatency()!= LL_FLASH_LATENCY_5)
  {
  }
  LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE1);
  LL_RCC_HSI_SetCalibTrimming(16);
  LL_RCC_HSI_Enable();

   /* Wait till HSI is ready */
  while(LL_RCC_HSI_IsReady() != 1)
  {

  }
  LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSI, LL_RCC_PLLM_DIV_8, 168, LL_RCC_PLLP_DIV_2);
  LL_RCC_PLL_Enable();

   /* Wait till PLL is ready */
  while(LL_RCC_PLL_IsReady() != 1)
  {

  }
  while (LL_PWR_IsActiveFlag_VOS() == 0)
  {
  }
  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_4);
  LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_2);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL);

   /* Wait till System clock is ready */
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL)
  {

  }
  LL_Init1msTick(168000000);
  LL_SetSystemCoreClock(168000000);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
