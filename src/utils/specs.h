#ifndef SPECS_H
#define SPECS_H

#include <stdint.h>
#include <stdbool.h>

#define MEM_SIZE 65536 // 65535 bytes (64KB)

// these need to be put in little endian on use
#define FIRM_BASE 0
#define PROG_BASE 8192
#define HEAP_BASE 49152
#define STACK_BASE 57344
#define RESERVED_BASE 61440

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
