# VcOpexOS v6.0 (C++17 + x86_64 Assembly)
Sistema operativo experimental en espacio de usuario escrito desde cero en C++17 y Ensamblador x86_64 puro (NASM).
Compilacion en macOS: nasm -f macho64 kernel_asm.asm -o kernel_asm.o && g++ -std=c++17 -O2 main.cpp gps_mac.mm kernel_asm.o -o vcopex_os
