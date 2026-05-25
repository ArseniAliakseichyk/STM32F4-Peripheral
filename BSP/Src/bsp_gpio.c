#include "bsp_gpio.h"

void BSP_LED_Init(void) {
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOD);

    LL_GPIO_SetPinMode(LED_PORT, LED_GREEN_PIN, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinOutputType(LED_PORT, LED_GREEN_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinSpeed(LED_PORT, LED_GREEN_PIN, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinPull(LED_PORT, LED_GREEN_PIN, LL_GPIO_PULL_NO);

    LL_GPIO_SetPinMode(LED_PORT, LED_ORANGE_PIN, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinOutputType(LED_PORT, LED_ORANGE_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinSpeed(LED_PORT, LED_ORANGE_PIN, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinPull(LED_PORT, LED_ORANGE_PIN, LL_GPIO_PULL_NO);

    LL_GPIO_SetPinMode(LED_PORT, LED_RED_PIN, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinOutputType(LED_PORT, LED_RED_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinSpeed(LED_PORT, LED_RED_PIN, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinPull(LED_PORT, LED_RED_PIN, LL_GPIO_PULL_NO);

    LL_GPIO_SetPinMode(LED_PORT, LED_BLUE_PIN, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinOutputType(LED_PORT, LED_BLUE_PIN, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinSpeed(LED_PORT, LED_BLUE_PIN, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinPull(LED_PORT, LED_BLUE_PIN, LL_GPIO_PULL_NO);

    // Initial state: Off
    LL_GPIO_ResetOutputPin(LED_PORT, LED_GREEN_PIN | LED_ORANGE_PIN | LED_RED_PIN | LED_BLUE_PIN);
}

void BSP_LED_On(uint32_t led_pin) {
    LL_GPIO_SetOutputPin(LED_PORT, led_pin);
}

void BSP_LED_Off(uint32_t led_pin) {
    LL_GPIO_ResetOutputPin(LED_PORT, led_pin);
}

void BSP_LED_Toggle(uint32_t led_pin) {
    LL_GPIO_TogglePin(LED_PORT, led_pin);
}

void BSP_Button_Init(void) {
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);

    // User button (Discovery) - active high, no pull
    LL_GPIO_SetPinMode(BTN_USER_PORT, BTN_USER_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_USER_PORT, BTN_USER_PIN, LL_GPIO_PULL_NO);

    // SW1-SW5 buttons (Extension board) - active low, pull-up required
    LL_GPIO_SetPinMode(BTN_SW1_PORT, BTN_SW1_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_SW1_PORT, BTN_SW1_PIN, LL_GPIO_PULL_UP);

    LL_GPIO_SetPinMode(BTN_SW2_PORT, BTN_SW2_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_SW2_PORT, BTN_SW2_PIN, LL_GPIO_PULL_UP);

    LL_GPIO_SetPinMode(BTN_SW3_PORT, BTN_SW3_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_SW3_PORT, BTN_SW3_PIN, LL_GPIO_PULL_UP);

    LL_GPIO_SetPinMode(BTN_SW4_PORT, BTN_SW4_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_SW4_PORT, BTN_SW4_PIN, LL_GPIO_PULL_UP);

    LL_GPIO_SetPinMode(BTN_SW5_PORT, BTN_SW5_PIN, LL_GPIO_MODE_INPUT);
    LL_GPIO_SetPinPull(BTN_SW5_PORT, BTN_SW5_PIN, LL_GPIO_PULL_UP);
}

uint8_t BSP_Button_ReadUser(void) {
    return (LL_GPIO_IsInputPinSet(BTN_USER_PORT, BTN_USER_PIN) == 1);
}

uint8_t BSP_Button_ReadSW(uint32_t btn_pin, GPIO_TypeDef *port) {
    // SW buttons are active low, return 1 if pressed
    return (LL_GPIO_IsInputPinSet(port, btn_pin) == 0);
}
