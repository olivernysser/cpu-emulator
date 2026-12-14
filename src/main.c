#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "utils/bits.h"
#include "utils/specs.h"
#include "loader/loader.h"

// HELPERS
// TODO: ADD REGISTER EDIT/READ FUNCTION, MOVE IMPL FUNCS TO impl/instructions.c

typedef void (* InstructionHandler)(cpu_t* cpu, memory_t* mem); // void foo_instruction(cpu_t *cpu);

void reg_dump(cpu_t* cpu) {
    printf("REG DUMP:\n");
    for (int i = 0; i < 8; i++) {
        printf("R%i: 0x%04X (%i)\n", i+1, cpu->reg[i], cpu->reg[i]);
    }
    printf("PC: 0x%04X (%i)\n", cpu->pc, cpu->pc);
    printf("SP: 0x%04X (%i)\n", cpu->sp, cpu->sp);
}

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
    printf("In the ijmp function");

    uint16_t imm16 = read_uint16(mem, cpu->pc+1);

    cpu->pc = imm16;
    printf("pc: %i\n", imm16);
}

InstructionHandler instruction_map[256] = {
  [0x00] = run_halt,
  [0x01] = run_program,
  [0x02] = run_data,
  [0x0A] = run_imov,
  [0x0B] = run_mov,
  [0x0C] = run_iadd,
  [0x0D] = run_add,
  [0x16] = run_ijmp
};

int main() {
    memory_t mem = {0};
    cpu_t cpu;

    load(&mem);

    cpu.pc = PROG_BASE;
    cpu.sp = STACK_BASE;

    printf("base: 0x%02X\n", mem.memory[8192]); // sanity check. Should always be 0x01

    // fetch, decode, execute
    cpu.running = true;
    while (cpu.running == true) {
        //fetch
        uint8_t opcode = read_uint8(&mem, cpu.pc);
        printf("running 0x%02X @ 0x%04X (%i)\n", opcode, cpu.pc, cpu.pc);

        // decode
        InstructionHandler handler = instruction_map[opcode];
        if (handler == NULL) {
            printf("Unknown opcode: 0x%02X", opcode);
            return 1;
        }

        // execute
        handler(&cpu, &mem);
    }

    reg_dump(&cpu);

    return 0;
}
