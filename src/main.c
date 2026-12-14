#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "utils/bits.h"
#include "utils/specs.h"
#include "loader/loader.h"
#include "impl/instructions.h"

// HELPERS
// TODO: ADD REGISTER EDIT/READ FUNCTION

typedef void (* InstructionHandler)(cpu_t* cpu, memory_t* mem); // void foo_instruction(cpu_t *cpu);

void reg_dump(cpu_t* cpu) {
    printf("REG DUMP:\n");
    for (int i = 0; i < 8; i++) {
        printf("R%i: 0x%04X (%i)\n", i+1, cpu->reg[i], cpu->reg[i]);
    }
    printf("PC: 0x%04X (%i)\n", cpu->pc, cpu->pc);
    printf("SP: 0x%04X (%i)\n", cpu->sp, cpu->sp);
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
