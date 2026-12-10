# course-lesson-01-counting

Lesson 1 of Miro Samek's "Modern Embedded Systems Programming" course: how a computer counts. A counter variable is incremented 21 times and watched in the Keil simulator.

## What it does
`main()` defines `unsigned counter = 0;` and runs `++counter;` 21 times. Nothing is printed or blinked. The point is to watch it in the debugger. The first version used a signed `int`, and the homework changed it to `unsigned` int.

## How it works
Built with Keil MDK Community (Arm Compiler 6, optimisation `-O0`) for the TM4C123 (Cortex-M4) and run in the **simulator**, so no board is needed. In the debugger I stepped one line at a time with the Disassembly, Registers, Memory and Locals views open.

## What I saw
- Each `++counter;` compiles to three instructions:
  ```
  LDR  r1,[sp,#0x00]   load counter from memory into R1
  ADDS r1,r1,#0x01     add 1 inside the CPU
  STR  r1,[sp,#0x00]   store R1 back to memory
  ```
  In the lesson video the variable stayed in register R1. In my build it lives on the stack at `sp+0`, and R1 only holds a copy while the value is being changed. This is the same with or without `volatile` at `-O0`.
- The Locals view shows 10 in decimal, and the Registers view shows `A` in hex, because both show the same value.

### Signed `int`
Setting `counter` to `0x7FFFFFFF` and stepping once gives `0x80000000`, which is the most negative number for a signed 32-bit `int`. Setting it to `0xFFFFFFFF` shows `-1`, and one more step gives `0`.

### Unsigned `int` (homework)
- Setting `counter` to `0x7FFFFFFF` and stepping once gives the same bits, `0x80000000`, but now it is read as 2147483648, not a negative number.
- Setting `counter` to `0xFFFFFFFF` shows 4294967295. One more step wraps it to `0x00000000`.
- The registers hold exactly the same bits as with `int`. Only the way the number is shown, and the comparisons the compiler would use, change.

## What I learned
- A variable can live in a register or in memory. The CPU only does arithmetic on registers, so changing a variable in memory takes a load, an add and a store.
- SP (R13) holds an address, the top of the stack. A local variable is reached as `[sp, #offset]`, with an offset the compiler chooses.
- PC (R15) holds the address of the next instruction. Instructions are just numbers in memory, and the Disassembly view shows the same bytes as the Memory view.
- One hex digit is one nibble (4 bits). A signed 32-bit integer uses two's complement, so counting past `0x7FFFFFFF` wraps to the most negative value.
- The CPU adds the same way for signed and unsigned. The type decides how the bits are read, and which comparison instructions the compiler uses.
- Unsigned counters wrap from the maximum back to 0, as my `byte` counter did on the Uno. Unsigned also has traps, such as `0 - 1` becoming a huge number.

## Next
Lesson 2: changing the flow of control (loops, `if`, `switch`).