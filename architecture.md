# Specs 
- `16` Bits
- Emulator RAM uses `64KB/65536B`
- Clock speed is `100Hz` (100 instructions/s)
- Little endian

# Loading a Program
The CPU doesn't load it on its own, it needs a loader to properly organize memory.
## .bin File Format
`Section 1: .program
Section 2: .data`

**.program** holds all program instructions for the CPU to run. This gets loaded into `0x0020`  
**.data** holds all constants. This gets loaded directly after `.program`

If a program exceeds the available program memory, the overloaded instructions will be ignored with no errors.

# ISA
Map of all the hexcodes, what they represent, when to use them, and their format

## Instructions
| Representation | Hexcode | Format |
| :--- | :---- | :---- |
| halt | 0x00 |
| .program | 0x01 |
| .data | 0x02 | 
| imov | 0x0A | reg, imm16
| mov | 0x0B | reg, reg
| iadd | 0x0C | reg, imm16
| add | 0x0D | reg, reg
| isub | 0x0E | reg, imm16
| sub | 0x0F | reg, reg
| imul | 0x10 | reg, imm16
| mul | 0x11 | reg, reg
| idiv | 0x12 | reg, imm16
| div | 0x13 | reg, reg
| icmp | 0x14 | reg, imm16
| cmp | 0x15 | reg, reg
| ijmp | 0x16 | imm16
| je | 0x17 | imm16
| jne | 0x18 | imm16
| jl | 0x19 | imm16
| jle | 0x1A | imm16
| jg | 0x1B | imm16
| jge | 0x1C | imm16
| istore | 0x1D | imm16, imm16
| store | 0x1E | imm16, reg
| iload | 0x1F | reg, imm16
| load | 0x20 | reg, reg



## Registers

| Representation | Hexcode
| :--- | :---- 
| r1 | 0x00
| r2 | 0x01
| r3 | 0x02
| r4 | 0x03
| r5 | 0x04
| r6 | 0x05
| r7 | 0x06
| r8 | 0x07
| pc | 0x08
| sp | 0x09

# Memory Map
| Width | Usage
| :--- | :---
| 0x0000-0xFF1F | Firmware/OS
| 0x0020-0xFFBF | Program Memory (.text/.data)
| 0x00C0-0xFFDF | Heap
| 0x00E0-0xFFEF | Stack
| 0x00F0-0xFFFF | Reserved
