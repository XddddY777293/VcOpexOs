#pragma once
#include "vc_fase3.hpp"
#include <sys/socket.h>
#include <netinet/in.h>

inline void app_vcbuild(const std::string& fuente, const std::string& salida) {
    if (!fs::exists(fuente)) {
        std::cout << "[VCBUILD] Error: No existe el archivo '" << fuente << "'.\n";
        return;
    }
    std::cout << "[VCBUILD] Compilando '" << fuente << "' enlazado con kernel_asm.o...\n";
    std::string cmd = "g++ -std=c++17 -O2 " + fuente + " kernel_asm.o -o " + salida + " 2>&1";
    std::string res = sys_exec(cmd.c_str());
    if (res.empty()) {
        std::cout << "[VCBUILD] Exito. Ejecutable generado: './" << salida << "' (usa 'vcrun_bin " << salida << "' para correrlo).\n";
    } else {
        std::cout << "[VCBUILD] Salida del compilador:\n" << res << "\n";
    }
}

inline void app_vchttp(const VcKernelState& k) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { std::cout << "[VCHTTP] Error al abrir socket.\n"; return; }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cout << "[VCHTTP] Puerto 8080 ocupado.\n";
        close(server_fd);
        return;
    }
    listen(server_fd, 3);
    std::cout << "\n[VCHTTP] Servidor Web nativo activo en http://localhost:8080\n";
    std::cout << "[VCHTTP] Abre esa direccion en Safari/Chrome (atendera 2 peticiones y volvera al Shell)...\n";

    for (int req = 1; req <= 2; ++req) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) continue;
        char buf[1024] = {0};
        read(client_fd, buf, sizeof(buf));

        std::ostringstream html;
        html << "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\nConnection: close\r\n\r\n"
             << "<html><body style='background:#0d1117;color:#58a6ff;font-family:monospace;padding:30px;'>"
             << "<h1>VcOpexOS v4.0 - Telemetria Web del Kernel</h1><hr>"
             << "<p><b>Usuario/Host:</b> " << k.usuario << "@" << k.host << "</p>"
             << "<p><b>Silicio:</b> " << k.cpu_vendor << " - " << k.cpu_modelo << " (" << k.nucleos << " nucleos)</p>"
             << "<p><b>Memoria RAM:</b> " << k.ram_gb << " GB | <b>Ciclos ASM (100k ops):</b> " << k.ciclos_asm << "</p>"
             << "<p><b>Ubicacion GPS:</b> Lat " << k.lat << ", Lon " << k.lon << " | <b>IP Local:</b> " << k.ip_local << "</p>"
             << "<p style='color:#3fb950;'>Servido directamente desde Sockets POSIX en C++17 + x86_64 ASM.</p>"
             << "</body></html>";
        std::string resp = html.str();
        send(client_fd, resp.c_str(), resp.size(), 0);
        close(client_fd);
        std::cout << "[VCHTTP] Peticion HTTP #" << req << " servida con exito.\n";
    }
    close(server_fd);
}

inline void app_vcdash(const VcKernelState& k) {
    std::cout << "\033[2J\033[1;1H";
    std::cout << "\033[1;36m+========================================================================+\n";
    std::cout << "|  VCOPEX-OS v4.0 DASHBOARD VISUAL (TUI)   |   SESION: " << std::left << std::setw(18) << k.usuario << "|\n";
    std::cout << "+====================================+===================================+\n";
    std::cout << "| [PANEL 1: SILICIO & RENDIMIENTO]   | [PANEL 2: RED & GEOLOCALIZACION]  |\n";
    std::cout << "| Vendor:  " << std::setw(26) << k.cpu_vendor << "| IP Local: " << std::setw(24) << k.ip_local << "|\n";
    std::cout << "| Nucleos: " << std::setw(26) << k.nucleos << "| Latitud:  " << std::setw(24) << k.lat << "|\n";
    std::cout << "| RAM GB:  " << std::setw(26) << k.ram_gb << "| Longitud: " << std::setw(24) << k.lon << "|\n";
    std::cout << "| Ciclos:  " << std::setw(26) << k.ciclos_asm << "| Procesos: " << std::setw(24) << k.procesos << "|\n";
    std::cout << "+====================================+===================================+\n";
    std::cout << "| [PANEL 3: ARCHIVOS EN DIRECTORIO ACTUAL]                               |\n";
    std::error_code ec;
    int shown = 0;
    for (const auto& e : fs::directory_iterator(k.ruta_actual, ec)) {
        if (++shown > 6) break;
        std::cout << "|  > " << std::setw(68) << e.path().filename().string() << "|\n";
    }
    std::cout << "+========================================================================+\033[0m\n";
}
