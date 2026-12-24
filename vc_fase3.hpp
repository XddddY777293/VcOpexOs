#pragma once
#include "vc_apps.hpp"
#include <bitset>
#include <thread>
#include <chrono>

extern "C" long bit_and_asm(long a, long b);
extern "C" long bit_or_asm(long a, long b);
extern "C" long bit_xor_asm(long a, long b);
extern "C" long bit_shl_asm(long a, long b);

inline void app_vctop(const VcKernelState& k) {
    std::cout << "\n=== VCTOP - MONITOR DE KERNEL EN TIEMPO REAL (3 ciclos) ===\n";
    for (int iter = 1; iter <= 3; ++iter) {
        unsigned long long c1 = leer_ciclos_cpu_asm();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        unsigned long long c2 = leer_ciclos_cpu_asm();
        std::cout << "\033[1;33m[Muestra " << iter << "/3]\033[0m Silicio: " << k.cpu_vendor
                  << " | Frecuencia medida: " << ((c2 - c1) * 2) / 1000000 << " MHz | RAM: " << k.ram_gb << " GB\n";
        std::cout << sys_exec("ps -eo pid,pcpu,pmem,comm -r | head -n 7") << "\n";
        std::cout << "------------------------------------------------------------\n";
    }
}

inline void app_vcdb(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "[VCDB] Uso:\n"
                  << "  vcdb create <tabla>\n"
                  << "  vcdb insert <tabla> <clave> <numero>\n"
                  << "  vcdb select <tabla>\n";
        return;
    }
    std::string accion = args[1];
    std::string archivo = args[2] + ".vcdb";

    if (accion == "create") {
        std::ofstream out(archivo);
        std::cout << "[VCDB] Tabla '" << args[2] << "' creada en disco.\n";
    } else if (accion == "insert" && args.size() >= 5) {
        std::ofstream out(archivo, std::ios::app);
        out << args[3] << " " << args[4] << "\n";
        std::cout << "[VCDB] Registro insertado en '" << args[2] << "'.\n";
    } else if (accion == "select") {
        std::ifstream in(archivo);
        if (!in) { std::cout << "[VCDB] Error: Tabla no existe.\n"; return; }
        std::string clave;
        long val;
        std::vector<long> valores;
        std::cout << "\n--- TABLA VCDB: " << args[2] << " ---\n";
        while (in >> clave >> val) {
            std::cout << "  KEY: " << std::left << std::setw(18) << clave << " | VAL: " << val << "\n";
            valores.push_back(val);
        }
        long total_asm = valores.empty() ? 0 : sumar_arreglo_asm(valores.data(), static_cast<long>(valores.size()));
        std::cout << "-----------------------------------\n";
        std::cout << "Filas: " << valores.size() << " | Suma total acelerada en ASM: " << total_asm << "\n";
    }
}

inline void app_vccpu() {
    std::cout << "\n=== VCCPU - LABORATORIO DE REGISTROS x86_64 EN VIVO ===\n";
    std::cout << "Instrucciones disponibles: ADD, SUB, MUL, AND, OR, XOR, SHL (escribe 'salir' para volver)\n";
    while (true) {
        std::string op;
        long rdi_val, rsi_val;
        std::cout << "\033[1;35m[x86_64 ASM]\033[0m> ";
        if (!(std::cin >> op)) break;
        std::transform(op.begin(), op.end(), op.begin(), ::toupper);
        if (op == "SALIR" || op == "EXIT") {
            std::cin.ignore(10000, '\n');
            break;
        }
        if (!(std::cin >> rdi_val >> rsi_val)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Formato: <INSTRUCCION> <RDI> <RSI> (ej. XOR 255 15)\n";
            continue;
        }
        long rax_res = 0;
        if (op == "ADD") rax_res = sumar_asm(rdi_val, rsi_val);
        else if (op == "SUB") rax_res = restar_asm(rdi_val, rsi_val);
        else if (op == "MUL") rax_res = multiplicar_asm(rdi_val, rsi_val);
        else if (op == "AND") rax_res = bit_and_asm(rdi_val, rsi_val);
        else if (op == "OR")  rax_res = bit_or_asm(rdi_val, rsi_val);
        else if (op == "XOR") rax_res = bit_xor_asm(rdi_val, rsi_val);
        else if (op == "SHL") rax_res = bit_shl_asm(rdi_val, rsi_val);
        else { std::cout << "Instruccion no soportada.\n"; continue; }

        std::cout << "  [RDI=" << rdi_val << ", RSI=" << rsi_val << "] -> RAX = " << rax_res
                  << " | HEX: 0x" << std::hex << rax_res << std::dec
                  << " | BIN(16b): " << std::bitset<16>(rax_res) << "\n";
    }
}
