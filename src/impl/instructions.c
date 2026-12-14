#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include "../utils/bits.h"


void run_halt(cpu_t* cpu, memory_t* mem) {
    printf("In the halt function\n");
    cpu->running = false;
    return;
}
void run_program(cpu_t* cpu, memory_t* mem) {
    printf("In the program function\n");
    cpu->pc++;
    return; // nop for now
}
void run_data(cpu_t* cpu, memory_t* mem) {
    printf("In the data function\n");
    cpu->pc++;
    return; // nop for now
}
void run_imov(cpu_t* cpu, memory_t* mem) {
    printf("In the imov function\n");

    uint8_t reg = read_uint8(mem, cpu->pc+1);
    uint16_t imm16 = read_uint16(mem, cpu->pc+2);

    cpu->reg[reg] = imm16;
    printf("reg: 0x%04X imm16: 0x%04X\n", cpu->reg[reg], imm16);
    cpu->pc+=4;
}

void run_mov(cpu_t* cpu, memory_t* mem) {
    printf("In the mov function\n");

    uint8_t reg1 = read_uint8(mem, cpu->pc+1);
    uint8_t reg2 = read_uint8(mem, cpu->pc+2);

    cpu->reg[reg1] = cpu->reg[reg2];
    printf("reg1: 0x%04X reg2: 0x%04X\n", cpu->reg[reg1], cpu->reg[reg2]);
    cpu->pc+=3;
}

void run_iadd(cpu_t* cpu, memory_t* mem) {
    printf("In the add function\n");

    uint8_t reg = read_uint8(mem, cpu->pc+1);
    uint8_t imm16 = read_uint16(mem, cpu->pc+2);

    cpu->reg[reg] += imm16;
    printf("reg: 0x%04X\n", cpu->reg[reg]);
    cpu->pc+=4;
}

void run_add(cpu_t* cpu, memory_t* mem) {
    printf("In the add function\n");

    uint8_t reg1 = read_uint8(mem, cpu->pc+1);
    uint8_t reg2 = read_uint8(mem, cpu->pc+2);

    cpu->reg[reg1] += cpu->reg[reg2];
    printf("reg1: 0x%04X reg2: 0x%04X\n", cpu->reg[reg1], cpu->reg[reg2]);
    cpu->pc+=3;
}

void run_ijmp(cpu_t* cpu, memory_t* mem) {
    printf("In the ijmp function\n");

    uint16_t imm16 = read_uint16(mem, cpu->pc+1);

    cpu->pc = imm16;
    printf("pc: %i\n", imm16);
}
