# STM32F4 Peripheral Firmware (LL + CMSIS)

**Bare-metal-style firmware for the STM32F407 (ARM Cortex-M4) built entirely on
the STM32 Low-Level (LL) drivers + CMSIS — no HAL abstraction.** A clean Board
Support Package (BSP) wraps eleven on-chip peripherals, driven by a single demo
app: blink + buttons, PWM, UART, an SPI accelerometer, an I²C scan, the internal
temperature sensor, a DAC output, an HD44780 LCD, and non-blocking DMA UART.

[![CI](https://github.com/ArseniAliakseichyk/STM32F4-Peripheral/actions/workflows/ci.yml/badge.svg)](https://github.com/ArseniAliakseichyk/STM32F4-Peripheral/actions/workflows/ci.yml)
![MCU](https://img.shields.io/badge/MCU-STM32F407%20(Cortex--M4)-03234B?logo=stmicroelectronics&logoColor=white)
![Drivers](https://img.shields.io/badge/drivers-LL%20%2B%20CMSIS-blue)
![Toolchain](https://img.shields.io/badge/build-CMake%20%2B%20arm--none--eabi--gcc-064F8C?logo=cmake&logoColor=white)
![license](https://img.shields.io/badge/license-MIT-green)

---

## What it is

A hands-on tour of the STM32F4 peripheral set written at the **register/LL level**
(`USE_FULL_LL_DRIVER`, no HAL). Each peripheral lives behind a small, readable BSP
module, so `main.c` reads like a product: initialise the peripherals, then run a
loop that reads a sensor and updates a display. The whole image is **~23 KB of
flash (2.2 %)** and **~2 KB RAM** on the F407.

## What it demonstrates

| Area | Concretely |
|---|---|
| **Register-level firmware** | STM32 LL drivers + CMSIS, no HAL; manual clock tree (HSI → PLL → 168 MHz) |
| **Peripherals** | GPIO, EXTI (NVIC), TIM (PWM), USART, SPI, I²C, ADC, DAC, DMA, SysTick |
| **Sensors / IO** | LIS3DSH accelerometer over SPI, HD44780 LCD, internal temp sensor, on-chip DAC |
| **Interrupts** | EXTI button handler with a user callback + software debounce; priority grouping |
| **Non-blocking IO** | UART streaming via DMA in the main loop |
| **Toolchain** | CMake + `arm-none-eabi-gcc`, CMSIS startup + custom linker script, CI that actually builds the ELF |

---

## Hardware

Target: **STM32F407VG Discovery** + a button/extension board.

| Peripheral | Pins / device | What the demo does |
|---|---|---|
| GPIO / LEDs | onboard LEDs (R/G/B/orange) | heartbeat blink + button feedback |
| EXTI buttons | user button (PA0) + SW1–SW5 | IRQ → callback → toggle LED / change PWM |
| TIM (PWM) | LCD backlight | 1 kHz PWM, duty cycled by the user button |
| USART2 | PA2 (TX) / PA3 (RX), 115200 | console log |
| SPI | LIS3DSH accelerometer | read `WHO_AM_I` (0x3F) + XYZ |
| I²C | bus scan | print addresses found on the bus |
| ADC | internal temperature sensor | MCU temperature in °C |
| DAC | PA4 | output 1.65 V (measurable) |
| DMA | USART2 TX | non-blocking telemetry from the loop |

## Architecture

```mermaid
graph TD
    APP[main.c — demo app] --> BSP
    subgraph BSP[BSP layer · BSP/Inc + BSP/Src]
        GPIO[bsp_gpio] ; EXTI[bsp_exti] ; TIM[bsp_tim] ; UART[bsp_uart]
        SPI[bsp_spi] ; I2C[bsp_i2c] ; ADC[bsp_adc] ; DAC[bsp_dac]
        DMA[bsp_dma] ; LCD[bsp_lcd] ; TICK[bsp_tick]
    end
    BSP --> LL[STM32 LL drivers + CMSIS]
    LL --> HW[STM32F407 peripherals]
```

### Interrupt flow (button → action)

```mermaid
graph TD
    BTN[Button press] --> IRQ[EXTI IRQ]
    IRQ --> H[EXTIx_IRQHandler]
    H --> CB[Button_Callback]
    CB --> ACT[toggle LED · change PWM duty · UART log · LCD update]
    ACT --> DEB[software debounce + clear EXTI flag]
```

---

## Build

Needs `arm-none-eabi-gcc` and CMake. No board required to compile.

```bash
cmake -B build -G "Unix Makefiles" --toolchain cmake/gcc-arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
arm-none-eabi-size build/STM32F4-Peripheral.elf
```

Produces `build/STM32F4-Peripheral.elf`. Flash with ST-LINK:

```bash
arm-none-eabi-objcopy -O binary build/STM32F4-Peripheral.elf firmware.bin
st-flash write firmware.bin 0x08000000     # or: openocd / STM32CubeProgrammer
```

CI (GitHub Actions + a mirrored `.gitlab-ci.yml`) installs the toolchain and runs
exactly this build on every push, so the badge above reflects a real compile.

## Repository layout

```
BSP/Inc, BSP/Src   11 peripheral driver modules (the code that matters)
Core/              CubeMX-generated app glue: main.c, IRQ table, syscalls, clock
cmake/             arm-none-eabi toolchain file + CubeMX CMake integration
Drivers/           vendored STM32 LL drivers + CMSIS (F407 only, trimmed)
startup_stm32f407xx.s, STM32F407XX_FLASH.ld   CMSIS startup + linker script
```

## License

The application code (`BSP/`, the user code in `Core/`) is released under the
[MIT License](LICENSE). Vendored components under `Drivers/` and the CMSIS startup
are © STMicroelectronics / ARM and keep their original licenses (see
`Drivers/CMSIS/LICENSE.txt` and the ST driver headers).
