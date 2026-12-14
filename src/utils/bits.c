#include <stdint.h>

#include "bits.h"
#include "specs.h"

uint8_t read_uint8(memory_t* mem, uint16_t address) {
    return mem->memory[address];
}

uint16_t read_uint16(memory_t* mem, uint16_t address) {
    uint16_t low = mem->memory[address];
    uint16_t high = mem->memory[address + 1];

    return low | (high << 8);
}

void write_uint8(memory_t* mem, uint16_t address, uint8_t value) {
    mem->memory[address] = value;
}

void write_uint16(memory_t* mem, uint16_t address, uint16_t value) {
    mem->memory[address] = value & 0xFF;
    mem->memory[address + 1] = (value >> 8) & 0xFF;
}
