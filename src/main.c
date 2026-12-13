#include <stdint.h>
#include <stdio.h>

#define MEM_SIZE 65536

typedef struct {
    uint16_t reg[8];
    uint16_t pc;
    uint16_t sp;
    uint8_t memory[MEM_SIZE];
} cpu_t;


int main() {
    cpu_t cpu;

    FILE *file = fopen("assembler/program.bin", "rb");

    if (file == NULL) {
        perror("Failed to open file");
        return 1;
    }

    size_t count = fread(cpu.memory, sizeof(uint8_t), sizeof(cpu.memory), file);

    for (size_t i = 0; i < count; i++) {
        printf("%02X\n", cpu.memory[i]);
    }

    fclose(file);

    return 0;
}
