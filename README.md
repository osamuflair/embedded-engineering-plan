# Embedded Engineering Plan

Self-directed journey into embedded systems development, following an 11-month learning plan. The Arduino phase (digital and analog I/O, timing, UART, I²C, SPI, interrupts, hardware timers, FreeRTOS) is finished. The STM32 phase is next, following Miro Samek's [Modern Embedded Systems Programming](https://www.state-machine.com/video-course) course.

Each folder is a standalone project, simulated using [Wokwi](https://wokwi.com) and built with PlatformIO.

## Projects
- `arduino-led-blink/` — Basic digital output: blinking the built-in LED using `pinMode`/`digitalWrite`/`delay`.
- `arduino-button-input/` — Digital input: reading a push button with `digitalRead` and `INPUT_PULLUP` to control an LED.
- `arduino-pwm-fade/` — Analog output: fades an LED on pin 3 up and down using PWM with `analogWrite`.
- `arduino-pot-brightness/` — Analog input: reading a potentiometer with `analogRead` and mapping its 0–1023 range onto PWM `analogWrite` to control LED brightness.
- `arduino-millis-blink/` — Non-blocking timing: blinks one LED with `millis()` instead of `delay()`, while a button controls a second LED with no lag.
- `arduino-multi-blink/` — Independent non-blocking timers: blinks three LEDs at different rates at the same time using `millis()`, with the LED data grouped in an array of structs.
- `arduino-button-debounce/` — Input filtering: toggles an LED with a push button and removes contact bounce using `millis()`, so one press flips it exactly once.
- `arduino-state-machine/` — State machines: one button cycles an LED through off, on, slow blink and fast blink, using an `enum` and a `switch` with `millis()` timing.
- `arduino-serial-control/` — Serial and UART: controls the LED state machine by typing single characters in the Serial monitor as well as with the button, using `Serial.available()` and `Serial.read()`.
- `arduino-serial-commands/` — UART text commands: sets the LED mode by typing whole words (`off`, `on`, `slow`, `fast`) into the Serial monitor, using a `char` buffer and `strcmp`, with the button still working.
- `arduino-i2c-scan/` — I²C: scans the bus with the `Wire` library and prints the address of every device that answers, using a DS1307 clock as the target.
- `arduino-i2c-rtc-read/` — I²C registers: reads the time (`HH:MM:SS`) from a DS1307 real-time clock using only `Wire`, decoding its BCD format with bit masking and shifting.
- `arduino-i2c-lcd-clock/` — Several I²C devices on one bus: shows the time from a DS1307 clock on a 16×2 LCD, with flicker-free error messages driven by a display state.
- `arduino-spi-shift-register/` — SPI with a 74HC595 shift register: a binary counter on 8 LEDs, sent as one byte with a latch.
- `arduino-external-interrupt/` — Interrupts: a button on an interrupt pin toggles an LED through an ISR with a debounce, and counters show one tap firing the interrupt 146 times.
- `arduino-timer-interrupt/` — Hardware timers: Timer1 in CTC mode fires an interrupt every second to blink an LED and count seconds, set up directly through the timer registers with no `millis()`.
- `arduino-freertos-tasks/` — FreeRTOS basics: two tasks (an LED blink and a Serial print) run by the scheduler with `xTaskCreate` and `vTaskDelay`, and an empty `loop()`.
- `course-lesson-01-counting/` — Lesson 1 of Miro Samek's embedded course: how a Cortex-M counts, stepping through a counter in the Keil simulator and watching it in the registers, memory and disassembly, with signed and unsigned overflow.
- `course-lesson-02-flow-of-control/` — Lesson 2 of Miro Samek's embedded course: how loops and branches work on a Cortex-M. A `while` loop, an unrolled version and an `if`/`else` on odd numbers, read in the Keil simulator through the disassembly (the compare and conditional branch, the jump back, and the jump over the else).