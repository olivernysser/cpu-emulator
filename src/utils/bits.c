#include <stdint.h>

#include "bits.h"

uint16_t little_endian(int hex) {
    return (hex >> 8) | (hex << 8);
}
