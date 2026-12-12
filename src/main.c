#include <stdint.h>
#include <stdio.h>

#define MEM_SIZE 65536

typedef struct {
    uint16_t reg[8];
    uint16_t pc;
    uint16_t sp;
    uint8_t memory[MEM_SIZE];
} cpu_t;

void load() {
    
}

int main() {
    printf("Hello, World!\n");
    cpu_t cpu;
    
    return 0;
}
