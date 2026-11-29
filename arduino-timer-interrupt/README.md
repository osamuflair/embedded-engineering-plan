# arduino-timer-interrupt

An LED that blinks once a second, driven by Timer1 on the ATmega328P. The chip's hardware timer fires an interrupt every second, with no `millis()` and no `delay()` anywhere in the program.

## What it does
- The LED on pin 6 is on for one second, then off for one second.
- Once a second the Serial monitor prints `Seconds: 1`, `Seconds: 2`, and so on.

## How it works
Timer1 is a 16-bit counter inside the chip. It counts the clock by itself, and my code only configures it.

1. **Slow the clock down.** The Uno's clock runs at 16 MHz. A prescaler of 1024 divides it, so the timer gets 16,000,000 / 1024 = 15,625 ticks per second.
2. **Choose the compare value.** The timer counts up to `OCR1A` and then fires. Counting starts at 0, so for one second `OCR1A = 15,625 - 1 = 15,624`.
3. **CTC mode.** The `WGM12` bit in `TCCR1B` makes the timer restart from 0 whenever it reaches `OCR1A`, instead of counting up to 65,535.
4. **Enable the interrupt.** The `OCIE1A` bit in `TIMSK1` lets the match call `ISR(TIMER1_COMPA_vect)`. Without it the timer still counts but the function never runs.
5. **Start it last.** The prescaler bits (`CS12` and `CS10`) in `TCCR1B` start the timer, so they're set last, with interrupts switched off during the setup (`noInterrupts()` and `interrupts()`).
6. **Keep the ISR short.** It writes the LED, flips the stored state and sets the `volatile` flag `second_passed`. `loop()` sees the flag, clears it, adds one to `seconds` and prints. `loop()` has no timing code.

## Wiring
| Part | Pin |
|---|---|
| LED anode | pin 6, through a 220 Ω resistor |
| LED cathode | GND |

Board: Arduino Uno (simulated in Wokwi with PlatformIO in VS Code).

## Result
The LED turns on for one second and off for one second, and the Serial monitor counts the seconds.

## What I learned
- A hardware timer counts on its own, and the code only sets it up. Arduino has no simple function for this, so the timer's registers are written directly: `TCCR1A`, `TCCR1B`, `OCR1A` and `TIMSK1`.
- A register is one byte, and each bit is a switch. Setting a bit uses `|=` with a mask such as `(1 << OCIE1A)`, the same masks and shifts as on the DS1307.
- The prescaler trades resolution for range: a larger prescaler lets the timer count for a longer time, but each tick covers more time.
- The timer is 16-bit so it can count up to 65,535. With a prescaler of 1024, one second is 15,625 ticks, which fits, and an 8-bit timer (max 255) could not hold it.
- Timer0 is used by `millis()` and `delay()`, so it can't be reused.
- The prescaler has to give a whole number. For 500 ms, prescaler 1024 gives 7,812.5 ticks, which can't be stored exactly. Prescaler 256 gives 31,250 ticks (`OCR1A = 31,249`), so it's exact.
- Counters start at 0, so `OCR1A` is always the number of ticks minus 1.
- A variable shared by the ISR and `loop()` must be `volatile`, and the ISR only sets a flag so that the real work happens in `loop()`.
- Forgetting `OCIE1A` doesn't cause an error. The timer runs, but the ISR never triggers.
- Forgetting `pinMode` on the LED pin makes the output silently do nothing.

## Next
FreeRTOS basics: running several tasks at once, with the scheduler deciding which one runs.