# SIMP Processor: Assembler and Instruction-Level Simulator in C

A two-part toolchain for SIMP, a simple 32-bit RISC-style teaching processor: an assembler that translates assembly into machine code, and a simulator that runs it, including interrupts, a hard disk, a monitor and other I/O devices.

Course project (Computer Structure), Electrical Engineering, Tel Aviv University. Done in a team of two.

## Goal

Model how a processor fetches, decodes and executes instructions, and how software interacts with hardware through I/O registers and interrupts.

## Languages and tools

- C (assembler and simulator), about 1,100 lines
- SIMP assembly (four test programs)
- Visual Studio 2022

## Assembler

- Multi-pass design: collects labels, parses the lines, fixes addresses, then writes the machine code
- Supports labels, comments, decimal and hexadecimal immediates, and the `.word` directive
- Uses one memory word for 8-bit immediates and two words for larger immediates and labels (`bigimm`)

## Simulator

- 22 instructions: arithmetic, logic, shifts, branches, `jal`, `lw`/`sw`, `in`/`out`, `reti`, `halt`
- 16 registers, 4096 x 32-bit memory
- Three interrupt sources: timer, disk and external
- Disk with 128 sectors of 128 words and a 1024-cycle access time
- 256 x 256 grayscale monitor, LEDs and 7-segment display
- Writes an instruction-by-instruction trace, plus final registers, memory, disk and cycle count

## Test programs and results

| Program | What it checks | Result | Cycles |
|---|---|---|---|
| `sort.asm` | Loops, memory access | 16 numbers sorted with bubble sort | 1,328 |
| `factorial.asm` | Recursion, stack | 5! = 120 | 99 |
| `rectangle.asm` | Monitor output | White rectangle drawn on screen | 1,298 |
| `disktest.asm` | Disk reads and writes | Sectors 0-3 summed into sector 4, all 128 words correct | 9,299 |

## Known limitations

- The disk test polls the disk status register. Interrupt handling is implemented, but these four programs do not exercise it.
- `monitor.yuv` is written as text, not as raw binary pixels.

## My role

My project partner and I worked together on all parts: the assembler, the simulator, the assembly test programs, and checking the outputs.
