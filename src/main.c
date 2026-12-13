#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MEM_SIZE 65536

typedef struct {
    uint8_t memory[MEM_SIZE];
} memory_t;

typedef struct {
    uint16_t reg[8];
    uint16_t pc;
    uint16_t sp;
} cpu_t;

uint16_t little_endian(int hex) {
    return (hex >> 8) | (hex << 8);
}

int main() {
    FILE* file = fopen("assembler/program.bin", "rb");

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char* buffer = malloc(file_size+1);

    if (buffer == NULL) {
        printf("malloc death");
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);

    //int value = little_endian(0x0200);

    //printf("Decimal: %u\n", value);
    //printf("Hex: 0x%X\n", value);

    int data = 0;
    memory_t mem;

    int base = 0x0020;

    for (size_t i = 0; i <= bytes_read-1; i++) { // which byte to read of the image file
        printf("Handling: %02X\n", buffer[i]);
        int mem_offset = 0; // place to put the next byte

        switch (buffer[i]) {
            case 0x00:
                mem.memory[mem_offset] = (uint8_t)0x00;
                mem_offset += 1;
                break;
            case 0x01:
                break;
            case 0x0A:
                mem.memory[mem_offset] = (uint8_t)0x0A;
                mem.memory[mem_offset+1] = (uint8_t)buffer[i+1];
                mem.memory[mem_offset+2] = (uint8_t)buffer[i+2];
                mem.memory[mem_offset+3] = (uint8_t)buffer[i+3];

                i+=3;
                mem_offset += 4;
                break;
            case 0x0B:
                mem.memory[mem_offset] = (uint8_t)0x0B;
        }
    }

    printf("\n");
    free(buffer);
    fclose(file);

    return 0;
}
