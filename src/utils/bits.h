#ifndef BITS_H
#define BITS_H

#include <stdint.h>

#include "specs.h"

uint8_t read_uint8(memory_t* mem, uint16_t address);
uint16_t read_uint16(memory_t* mem, uint16_t address);
void write_uint8(memory_t* mem, uint16_t address, uint8_t value);
void write_uint16(memory_t* mem, uint16_t address, uint16_t value);
uint8_t fetch_uint8(cpu_t* cpu, memory_t* mem);
uint16_t fetch_uint16(cpu_t* cpu, memory_t* mem);

#endif
