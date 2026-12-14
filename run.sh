#!/bin/bash
set -e

clear
python src/assembler/main.py --build src/assembler/in.asm src/assembler/program.bin --read src/assembler/program.bin --showlogs
gcc src/loader/loader.c src/utils/bits.c src/impl/instructions.c src/main.c -o out/emulator
./out/emulator
