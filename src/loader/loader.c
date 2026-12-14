#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "loader.h"
#include "../utils/specs.h"
#include "../utils/bits.h"

void consumex(memory_t *mem, const char *buf, int *mem_offset, size_t *index, size_t count) {
    memcpy(&mem->memory[*mem_offset], &buf[*index], count);

    *mem_offset += count;
    *index += count - 1;
}

void load(memory_t* mem) {
    FILE* file = fopen("src/assembler/program.bin", "rb"); // TODO: put the file as an arg
    if (file == NULL) {
        perror("file death");
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char* buffer = malloc(file_size + 1);
    if (buffer == NULL) {
        printf("malloc death\n");
        fclose(file);
        return;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);

    // LOADER
    int mem_offset = little_endian(PROG_BASE);
    printf("Program base: %i\n", mem_offset);

    for (size_t i = 0; i < bytes_read; i++) {
        uint8_t opcode = (uint8_t)buffer[i];
        printf("Handling: %02X @ %i\n", opcode, mem_offset);

        switch (opcode) {
            // ONE BYTE
            case 0x00: // halt
                consumex(mem, buffer, &mem_offset, &i, 1);
                break;
            case 0x01: // .program
                consumex(mem, buffer, &mem_offset, &i, 1);
                break;
            case 0x02: // .data
                consumex(mem, buffer, &mem_offset, &i, 1);
                break;

            // THREE BYTE
            case 0x16: //ijmp
            case 0x0B: // mov
                consumex(mem, buffer, &mem_offset, &i, 3);
                break;

            // FOUR BYTE
            case 0x0A: // imov
                consumex(mem, buffer, &mem_offset, &i, 4);
                break;
        }
    }

    printf("\n");
    free(buffer);
    fclose(file);
}
