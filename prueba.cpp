#include <iostream>
extern "C" long sumar_asm(long a, long b);
int main() {
    std::cout << "Suma ASM: " << sumar_asm(500, 250) << "\n";
    return 0;
}
