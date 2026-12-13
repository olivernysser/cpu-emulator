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

## Registers

| Representation | Hexcode
| :--- | :---- 
| r1 | 0x01
| r2 | 0x02
| r3 | 0x03
| r4 | 0x04
| r5 | 0x05
| r6 | 0x06
| r7 | 0x07
| r8 | 0x08
| pc | 0x09
| sp | 0x0A

# Memory Map
| Width | Usage
| :--- | :---
| 0x0000-0xFF1F | Firmware/OS
| 0x0020-0xFFBF | Program Memory (.text/.data)
| 0x00C0-0xFFDF | Heap
| 0x00E0-0xFFEF | Stack
| 0x00F0-0xFFFF | Reserved
