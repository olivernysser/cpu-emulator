#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEM_SIZE 65536

typedef struct {
    uint8_t memory[MEM_SIZE];
} memory_t;

typedef struct {
    uint16_t reg[8];
    uint16_t pc;
    uint16_t sp;
} cpu_t;

// HELPERS
// TODO: ADD REGISTER/MEM EDIT FUNCTIONS
uint16_t little_endian(int hex) {
    return (hex >> 8) | (hex << 8);
}

void consumex(memory_t *mem, const char *buf, int *mem_offset, size_t *index, size_t count) {
    memcpy(&mem->memory[*mem_offset], &buf[*index], count);

    *mem_offset += count;
    *index += count - 1;
}

int main() {
    FILE* file = fopen("assembler/program.bin", "rb");
    if (file == NULL) {
        perror("file death");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char* buffer = malloc(file_size + 1);
    if (buffer == NULL) {
        printf("malloc death\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);

    // LOADER
    int base = little_endian(0x0020);
    int mem_offset = base;
    printf("Program base: %i\n", base);
    memory_t mem = {0};

    for (size_t i = 0; i < bytes_read; i++) {
        uint8_t opcode = (uint8_t)buffer[i];
        printf("Handling: %02X @ %i\n", opcode, mem_offset);

        switch (opcode) {
            // ONE BYTE
            case 0x00:
            case 0x01:
            case 0x02:
                consumex(&mem, buffer, &mem_offset, &i, 1);
                break;

            // THREE BYTE
            case 0x0B:
                consumex(&mem, buffer, &mem_offset, &i, 3);
                break;

            // FOUR BYTE
            case 0x0A:
                consumex(&mem, buffer, &mem_offset, &i, 4);
                break;
        }
    }



    printf("\n");
    free(buffer);
    fclose(file);

    return 0;
}
