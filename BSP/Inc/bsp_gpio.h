#ifndef BSP_GPIO_H
#define BSP_GPIO_H

#include "main.h"

// LEDs
#define LED_GREEN_PIN    LL_GPIO_PIN_12
#define LED_ORANGE_PIN   LL_GPIO_PIN_13
#define LED_RED_PIN      LL_GPIO_PIN_14
#define LED_BLUE_PIN     LL_GPIO_PIN_15
#define LED_PORT         GPIOD

// Buttons
#define BTN_USER_PIN     LL_GPIO_PIN_0
#define BTN_USER_PORT    GPIOA

#define BTN_SW1_PIN      LL_GPIO_PIN_11
#define BTN_SW1_PORT     GPIOC
#define BTN_SW2_PIN      LL_GPIO_PIN_15
#define BTN_SW2_PORT     GPIOA
#define BTN_SW3_PIN      LL_GPIO_PIN_9
#define BTN_SW3_PORT     GPIOC
#define BTN_SW4_PIN      LL_GPIO_PIN_6
#define BTN_SW4_PORT     GPIOC
#define BTN_SW5_PIN      LL_GPIO_PIN_8
#define BTN_SW5_PORT     GPIOC

void BSP_LED_Init(void);
void BSP_LED_On(uint32_t led_pin);
void BSP_LED_Off(uint32_t led_pin);
void BSP_LED_Toggle(uint32_t led_pin);

void BSP_Button_Init(void);
uint8_t BSP_Button_ReadUser(void);
uint8_t BSP_Button_ReadSW(uint32_t btn_pin, GPIO_TypeDef *port);

#endif // BSP_GPIO_H
