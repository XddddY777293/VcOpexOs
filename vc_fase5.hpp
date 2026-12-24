#pragma once
#include "vc_fase4.hpp"
#include <arpa/inet.h>
#include <atomic>

inline std::atomic<bool> cron_activo{false};

inline void app_vcnet(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "[VCNET] Uso:\n"
                  << "  vcnet listen <puerto>              - Espera un mensaje entrante TCP\n"
                  << "  vcnet send <ip> <puerto> <mensaje> - Envia mensaje TCP a otro nodo VcOpexOS\n";
        return;
    }
    if (args[1] == "listen") {
        int port = std::stoi(args[2]);
        int srv = socket(AF_INET, SOCK_STREAM, 0);
        int opt = 1;
        setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(port);
        if (bind(srv, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
            std::cout << "[VCNET] Error: Puerto " << port << " ocupado.\n";
            close(srv);
            return;
        }
        listen(srv, 1);
        std::cout << "[VCNET] Escuchando en puerto " << port << " (esperando conexion TCP)...\n";
        int cli = accept(srv, nullptr, nullptr);
        if (cli >= 0) {
            char buf[512] = {0};
            read(cli, buf, sizeof(buf) - 1);
            std::cout << "\033[1;33m[MENSAJE RECIBIDO DE RED]:\033[0m " << buf << "\n";
            close(cli);
        }
        close(srv);
    } else if (args[1] == "send" && args.size() >= 5) {
        std::string ip = args[2];
        int port = std::stoi(args[3]);
        std::string msg;
        for (size_t i = 4; i < args.size(); ++i) msg += args[i] + " ";

        int sock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in dest{};
        dest.sin_family = AF_INET;
        dest.sin_port = htons(port);
        inet_pton(AF_INET, ip.c_str(), &dest.sin_addr);

        if (connect(sock, (struct sockaddr*)&dest, sizeof(dest)) == 0) {
            send(sock, msg.c_str(), msg.size(), 0);
            std::cout << "[VCNET] Paquete enviado a " << ip << ":" << port << " (" << msg.size() << " bytes).\n";
        } else {
            std::cout << "[VCNET] Error: No se pudo conectar con " << ip << ":" << port << "\n";
        }
        close(sock);
    }
}

inline void app_vccron(const std::vector<std::string>& args) {
    if (args.size() >= 2 && args[1] == "stop") {
        cron_activo = false;
        std::cout << "[VCCRON] Planificador de tareas detenido.\n";
        return;
    }
    if (args.size() < 3) {
        std::cout << "[VCCRON] Uso: vccron <segundos> <comando_sistema> | vccron stop\n";
        return;
    }
    int segs = std::stoi(args[1]);
    std::string tarea;
    for (size_t i = 2; i < args.size(); ++i) tarea += args[i] + " ";

    cron_activo = true;
    std::cout << "[VCCRON] Tarea programada cada " << segs << "s en segundo plano: '" << tarea << "'\n";
    std::thread([segs, tarea]() {
        while (cron_activo) {
            std::this_thread::sleep_for(std::chrono::seconds(segs));
            if (!cron_activo) break;
            unsigned long long c = leer_ciclos_cpu_asm();
            std::cout << "\n\033[1;36m[CRON AUTO | RDTSC:" << c << "]\033[0m Ejecutando: " << tarea << "\n";
            if (tarea.find("calc") == 0) std::cout << "  -> Latido ASM OK: " << sumar_asm(100, 200) << "\n";
            else std::cout << "  -> " << sys_exec("date") << "\n";
        }
    }).detach();
}
