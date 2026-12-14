#ifndef LOADER_H
#define LOADER_H

#include <stdio.h>

#include "../utils/specs.h"

void consumex(memory_t *mem, const char *buf, int *mem_offset, size_t *index, size_t count);
void load(memory_t* mem);

#endif
