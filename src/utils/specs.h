#ifndef SPECS_H
#define SPECS_H

#include <stdint.h>
#include <stdbool.h>

#define MEM_SIZE 65536 // 65535 bytes (64KB)

// these need to be put in little endian on use
#define FIRM_BASE 0x0000
#define PROG_BASE 0x0020
#define HEAP_BASE 0x00C0
#define STACK_BASE 0x00E0
#define RESERVED_BASE 0x00F0

typedef struct {
    uint8_t memory[MEM_SIZE];
} memory_t;

typedef struct {
    uint16_t reg[8];
    uint16_t pc;
    uint16_t sp;
    bool running;
} cpu_t;

#endif
