# arduino-freertos-tasks

Two FreeRTOS tasks running on an Arduino Uno: one blinks an LED, the other prints a message over Serial. Each task has its own endless loop and its own delays, and a scheduler decides which one runs. `loop()` is empty.

## What it does
- The LED on pin 6 is on for 480 ms, then off for 480 ms.
- The Serial monitor prints `Hello` every 960 ms.
- Both run at the same time, with no `millis()`, no `delay()` and no flags.

## How it works
FreeRTOS is a small real-time operating system. Instead of one `loop()` doing everything in turn, the program is split into tasks, and a scheduler switches between them.

1. **Create the tasks.** `xTaskCreate()` is called once per task in `setup()`, with the function to run, a name, a stack size, a priority, and no argument. The scheduler starts on its own when `setup()` ends.
2. **Tasks never return.** Each task is an endless `for (;;)` loop. `TaskBlink` and `TaskPrint` take a `void *` argument because FreeRTOS requires it, even though neither uses it.
3. **Sleep with `vTaskDelay`.** While a task waits, the scheduler runs other tasks. It is not the same as `delay()`, which would hold up everything.
4. **Priorities.** The blink task has priority 1 and the print task has priority 0, so blink wins if both are ready. Both spend nearly all of their time asleep, so in practice they never compete.
5. **`loop()` is empty.** The scheduler runs the program now, so `loop()` has nothing to do.

## Wiring
| Part | Pin |
|---|---|
| LED anode | pin 6, through a 220 Ω resistor |
| LED cathode | GND |

Board: Arduino Uno (simulated in Wokwi with PlatformIO in VS Code). The FreeRTOS library is `feilipu/FreeRTOS`, listed under `lib_deps` in `platformio.ini`.

## Result
The LED blinks while `Hello` prints about once a second, and the two tasks run side by side without interfering.

## What I learned
- An RTOS splits a program into tasks with their own loops, and a scheduler decides which one runs. This replaces the flags and timers I used before to make several things happen together.
- `vTaskDelay()` puts only the calling task to sleep, and the rest of the program keeps running. `delay()` blocks everything.
- The chip has one core, so only one task runs at any instant. The scheduler switches between them so quickly that they look simultaneous. A sleeping task costs nothing.
- Every task has its own stack, and the Uno has only 2 KB of RAM, so only a few small tasks fit. A task with too small a stack overflows into other memory, which can crash it or reset the board.
- The FreeRTOS tick on the Uno is 16 ms (`portTICK_PERIOD_MS` expands to `1 << 4`), and `vTaskDelay` counts whole ticks. A delay that isn't a multiple of 16 is rounded down, so I used 480 and 960. I first assumed 15 ms and had to check the macro.
- RTOS delays are therefore only about 16 ms accurate. For exact timing I use a hardware timer, as in `arduino-timer-interrupt`.
- Function definitions must match their prototypes exactly. In C++ a different parameter list makes a different function, so a mismatch gives a linker error.
- A peripheral still needs its setup call: with no `Serial.begin()`, the print task ran but showed nothing.

## Next
The Arduino phase is finished. Next is the STM32 phase: registers and the memory map, then interrupts and debugging on a more capable chip.