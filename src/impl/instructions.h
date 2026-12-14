#ifndef IMPL_H
#define IMPL_H

#include "../utils/specs.h"

void run_halt(cpu_t* cpu, memory_t* mem);
void run_program(cpu_t* cpu, memory_t* mem);
void run_data(cpu_t* cpu, memory_t* mem);
void run_imov(cpu_t* cpu, memory_t* mem);
void run_mov(cpu_t* cpu, memory_t* mem);
void run_iadd(cpu_t* cpu, memory_t* mem);
void run_add(cpu_t* cpu, memory_t* mem);
void run_ijmp(cpu_t* cpu, memory_t* mem);

#endif
