# VcOpexOS v6.0 (C++17 + x86_64 Assembly)

Sistema operativo experimental en espacio de usuario disenado desde cero con **C++17** y **Ensamblador x86_64 puro (NASM)**, inspirado en la arquitectura minimalista y modular de Arch Linux.

## Subsistemas Incluidos
- **kernel_asm.asm:** Aritmetica de 64 bits, lectura de silicio (CPUID, RDTSC), calculo vectorial GPS (SSE2), cifrado XOR en memoria, hashing DJB2, compresion RLE y PRNG XORSHIFT64.
- **vcbrain / vczip / vcgame:** Motor heuristico local de analisis de codigo, compresor RLE en ASM y videojuego Space Dodge.
- **vcdash / vctop / vccpu:** Interfaz visual TUI en terminal, monitor de procesos en tiempo real y laboratorio de registros x86_64.
- **vcdb / vchttp / vcnet / vccron:** Base de datos relacional acelerada en ASM, servidor web POSIX (puerto 8080), mensajeria TCP entre nodos y planificador de tareas.
- **vpm / vcedit / vcbuild:** Gestor de paquetes persistente, editor de codigo integrado y compilador de binarios nativos.

## Compilacion rapida (macOS x86_64)
nasm -f macho64 kernel_asm.asm -o kernel_asm.o && g++ -std=c++17 -O2 main.cpp gps_mac.mm kernel_asm.o -o vcopex_os && ./vcopex_os

> **Note for English speakers:** VcOpexOs is natively crafted in Spanish for the Hispanic developer community. However, **Pull Requests for English localization/translations are warmly welcomed!** Feel free to fork the repository and contribute
> 
