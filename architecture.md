# CPU Emulator 
- `16` Bits
- Emulator RAM uses `64KB/65536B`
- Clock speed is `100Hz` (100 instructions/s)

## Loading a Program
The CPU doesn't load it on its own, it needs a loader to properly organize memory.
### .bin File Format
`Section 1: .program
Section 2: .data`

**.program** holds all program instructions for the CPU to run. This gets loaded into ____  
**.data** holds all constants. This gets loaded into ____
