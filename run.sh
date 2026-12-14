#!/bin/bash
set -e

clear
python assembler/main.py --build assembler/in.asm assembler/program.bin --read assembler/program.bin
gcc src/loader/loader.c src/utils/bits.c src/main.c -o out/emulator
./out/emulator
