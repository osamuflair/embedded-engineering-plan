# course-lesson-02-flow-of-control

Lesson 2 of Miro Samek's "Modern Embedded Systems Programming" course: how a Cortex-M changes the flow of control. A counter is run through a `while` loop, an unrolled loop and an `if`/`else`, and the generated instructions are read in the Keil simulator.

## What it does
`main()` counts `counter` from 0 to 21 in a `while` loop. Inside the loop, `++counter;` is followed by an `if`/`else` on `counter & 1` that adds to `odd_count` or `even_count`. Nothing is printed or blinked. The point is to read the disassembly. The git history holds the three versions: the plain `while` loop, the unrolled loop (three `++counter;` per pass) and the `if`/`else` version that is in `main.c` now.

## How it works
Built with Keil MDK Community (Arm Compiler 6, optimisation `-O0`) for the TM4C123 and run in the **simulator**. The build gives two "set but not used" warnings for `odd_count` and `even_count`. They are expected, because the counters exist only to study the `if`/`else` in the disassembly.

## What I saw

### The `while` loop
```
0x4CE  LDR  r0,[sp,#0x00]   load counter
0x4D0  CMP  r0,#0x14        compare with 20, keep only the flags
0x4D2  BGT  0x4DE           leave the loop if counter > 20
...
0x4DC  B    0x4CE           jump back to the test
```
- `counter < 21` became "leave if `counter > 20`". For whole numbers it means the same.
- The test is at the top of the loop and `counter` lives in memory (`[sp,#0]`), so each pass loads, adds and stores it, with two jumps per pass. The lesson video, built with a different compiler and optimisation, keeps `counter` in a register and tests at the bottom with one jump.
- `-O0` also leaves jumps that go to the next instruction (`B 0x4CE` at `0x4CC`). They do nothing.

### Branch encoding
A branch holds a distance, not an address. `target = address of the branch + 4 + offset × 2`. Example: `0x4D2  DC04  BGT 0x4DE`. `DC` is "BGT", the offset is 4, and `0x4D2 + 4 + 8 = 0x4DE`.

### The unrolled loop
With three `++counter;` per pass, the loop runs 7 times instead of 21, and the test runs 8 times instead of 22. It only ends at exactly 21 because 21 is a multiple of 3. The end of `main` moved from `0x4E0` to `0x4EC`, 12 bytes later, which is two extra copies of the 6-byte `LDR`/`ADDS`/`STR` group.

### The `if`/`else`
- `SUB sp,sp,#0x10` reserves 16 bytes: `counter` at `[sp,#8]`, `odd_count` at `[sp,#4]`, `even_count` at `[sp,#0]` and one spare slot at `[sp,#0xC]`.
- `counter & 1` is not an `AND`. It is `LDRB` (one byte) followed by `LSLS r0,r0,#31`, which pushes bit 0 to the top, so the result is 0 only for even numbers.
- `CBZ r0,0x4F2` jumps to the `else` body when the result is 0 (even). The odd branch ends with `B 0x4FA`, which jumps over the `else`.
- At `return 0;` the Locals view shows `counter` = `0x15`, `odd_count` = `0xB` and `even_count` = `0xA`.

## What I learned
- An instruction is `MNEMONIC destination, input, input`, and not every instruction has three operands.
- Flash holds the program and is only read while it runs. RAM holds the variables and the stack, and the registers are inside the CPU.
- `LDR` copies RAM to a register and `STR` copies a register to RAM. `[sp,#4]` means SP plus 4 bytes, an offset, not address 4.
- `SUB sp,sp,#N` reserves stack space so that interrupts and calls cannot overwrite the local variables.
- `CMP` subtracts and throws the answer away, keeping only the flags. A conditional branch such as `BGT` or `CBZ` reads them.
- Unrolling saves tests and jumps but only fits when the count divides evenly.

## Next
Compile with `-O1` and compare the loop, then lesson 3.