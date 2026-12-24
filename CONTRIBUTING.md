# Guia de Contribucion - VcOpexOS

Gracias por tu interes en mejorar **VcOpexOS**. Este proyecto es 100% Open Source y esta abierto a programadores y entusiastas de los sistemas operativos, C++ y Ensamblador.

## Reglas de Arquitectura
1. **C++17 y Ensamblador Puro:** No agregar dependencias externas pesadas (como Python, Node.js o librerias de terceros). Todo debe compilarse con `nasm` y `g++`.
2. **Modularidad:** Cada subsistema nuevo debe vivir en su propio archivo `.hpp` e integrarse limpiamente en `main.cpp`.
3. **Aceleracion en Silicio:** Cualquier operacion critica de memoria, cifrado, hashing o calculo numerico debe implementarse en `kernel_asm.asm` respetando la convencion System V AMD64 ABI (con prefijo `_` en macOS).

## Como enviar mejoras
1. Haz un **Fork** de este repositorio.
2. Crea una rama nueva (`git checkout -b feature/mi-mejora`).
3. Asegurate de que compile sin errores (`nasm -f macho64 kernel_asm.asm -o kernel_asm.o && g++ -std=c++17 -O2 main.cpp gps_mac.mm kernel_asm.o -o vcopex_os`).
4. Abre un **Pull Request** explicando tu nueva funcion.
