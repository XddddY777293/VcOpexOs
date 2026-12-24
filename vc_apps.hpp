#pragma once
#include "vc_core.hpp"
#include <sstream>

inline void app_vcedit(const std::string& archivo) {
    std::vector<std::string> lineas;
    std::ifstream in(archivo);
    std::string l;
    while (std::getline(in, l)) lineas.push_back(l);
    in.close();

    std::cout << "\n=== VCEDIT v1.0 | Editando: " << archivo << " ===\n";
    std::cout << "Escribe texto linea por linea. Comandos: ':ver' (mostrar), ':limpiar' (borrar todo), ':wq' (guardar y salir)\n";
    if (!lineas.empty()) {
        std::cout << "--- Contenido actual ---\n";
        for (size_t i = 0; i < lineas.size(); ++i) std::cout << i + 1 << " | " << lineas[i] << "\n";
    }

    while (true) {
        std::cout << lineas.size() + 1 << "> ";
        if (!std::getline(std::cin, l)) break;
        if (l == ":wq") {
            std::ofstream out(archivo);
            for (const auto& ln : lineas) out << ln << "\n";
            std::cout << "[VCEDIT] Guardado (" << lineas.size() << " lineas) en '" << archivo << "'.\n";
            break;
        } else if (l == ":ver") {
            for (size_t i = 0; i < lineas.size(); ++i) std::cout << i + 1 << " | " << lineas[i] << "\n";
        } else if (l == ":limpiar") {
            lineas.clear();
            std::cout << "[VCEDIT] Buffer vaciado.\n";
        } else {
            lineas.push_back(l);
        }
    }
}

inline void app_useradd(const std::string& user, const std::string& pass) {
    unsigned long long hash = hash_password_asm(pass.c_str());
    std::ofstream out(".vc_shadow", std::ios::app);
    out << user << ":" << hash << ":USER\n";
    std::cout << "[AUTH ASM] Usuario '" << user << "' registrado. Hash DJB2 (64-bit): 0x" << std::hex << hash << std::dec << "\n";
}

inline bool app_login(VcKernelState& k, const std::string& user, const std::string& pass) {
    unsigned long long hash_input = hash_password_asm(pass.c_str());
    std::ifstream in(".vc_shadow");
    std::string linea;
    while (std::getline(in, linea)) {
        size_t p1 = linea.find(':');
        size_t p2 = linea.rfind(':');
        if (p1 != std::string::npos && p2 != std::string::npos && p1 != p2) {
            std::string u = linea.substr(0, p1);
            unsigned long long h = std::stoull(linea.substr(p1 + 1, p2 - p1 - 1));
            std::string r = linea.substr(p2 + 1);
            if (u == user && h == hash_input) {
                k.usuario = u;
                k.rol = r;
                std::cout << "[AUTH ASM] Acceso concedido. Bienvenido a VcOpexOS, " << u << " [" << r << "].\n";
                return true;
            }
        }
    }
    std::cout << "[AUTH ASM] Error: Usuario o clave incorrectos.\n";
    return false;
}
