# stm32-led-blink

The first project of the STM32 phase: blink the onboard LED of an STM32 Blue Pill (STM32F103C8) using ST's HAL library in C, built with PlatformIO in VS Code and simulated in Wokwi.

## Plan
- Set up the PlatformIO project for the Blue Pill with the `stm32cube` framework.
- Switch on the clock for the GPIO port that PC13 belongs to, then configure PC13 as an output.
- Toggle the LED every 500 ms.
- Note what differs from the Arduino Uno: the chip, the clock, the memory and the pin naming.

## Status
Project scaffolded. The code is not written yet.