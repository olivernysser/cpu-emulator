#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "utils/bits.h"
#include "utils/specs.h"
#include "loader/loader.h"

// HELPERS
// TODO: ADD REGISTER/MEM EDIT FUNCTIONS

void reg_dump(cpu_t* cpu) {
    printf("REG DUMP:\n");
    for (int i = 0; i < 8; i++) {
        printf("R%i: 0x%04X (%i)\n", i+1, cpu->reg[i], cpu->reg[i]);
    }
    printf("PC: 0x%04X (%i)\n", cpu->pc, cpu->pc);
    printf("SP: 0x%04X (%i)\n", cpu->sp, cpu->sp);
}

int main() {
    memory_t mem = {0};
    cpu_t cpu;
    load(&mem);

    cpu.pc = little_endian(PROG_BASE);
    cpu.sp = little_endian(STACK_BASE);

    printf("base: 0x%02X\n", mem.memory[little_endian(0x0020)]); // sanity check. Should always be 0x01

    reg_dump(&cpu);

    return 0;
}
