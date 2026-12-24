#include "vc_fase6.hpp"

void mostrar_neofetch(const VcKernelState& k) {
    std::cout << "\n  __     __   ___                  ___  ____  \n"
              << "  \\ \\   / /__| _ \\ _ __   ___ __  / _ \\/ ___| \n"
              << "   \\ \\ / / __| | | | '_ \\ / _ \\ \\/ / | | \\___ \\ \n"
              << "    \\ V / (__| |_| | |_) |  __/>  <| |_| |___) |\n"
              << "     \\_/ \\___|\\___/| .__/ \\___/_/\\_\\\\___/|____/ \n"
              << "                   |_|   Kernel v6.0 Open-Source\n"
              << "  ----------------------------------------------\n"
              << "  OS:       VcOpexOS x86_64 | Role: " << k.rol << "\n"
              << "  Host:     " << k.usuario << "@" << k.host << "\n"
              << "  Silicon:  " << k.cpu_vendor << " | " << k.cpu_modelo << "\n"
              << std::fixed << std::setprecision(2)
              << "  Memory:   " << k.ram_gb << " GB RAM | Free Disk: " << k.disco_gb << " GB\n"
              << "  ASM Perf: " << k.ciclos_asm << " cycles | Procs: " << k.procesos << "\n"
              << "  Network:  " << k.ip_local << " | GPS: " << std::setprecision(4) << k.lat << ", " << k.lon << "\n"
              << "  Packages: " << k.paquetes_instalados.size() << " (vpm) | License: MIT\n\n";
}

void ejecutar_vpm(VcKernelState& k, const std::vector<std::string>& args) {
    std::map<std::string, std::string> repo = {
        {"crypto-vault", "Cifrado XOR y Hashing DJB2 en ASM"},
        {"proc-top",     "Monitor de procesos en vivo (vctop)"},
        {"vcdb-engine",  "Base de datos relacional (vcdb)"},
        {"cpu-lab",      "Laboratorio de registros x86_64 (vccpu)"},
        {"vc-httpd",     "Servidor web POSIX en puerto 8080 (vchttp)"},
        {"vc-sdk",       "Compilador integrado (vcbuild)"},
        {"vc-netmesh",   "Mensajeria TCP (vcnet)"},
        {"vc-cron",      "Planificador de tareas (vccron)"},
        {"vc-brain",     "Motor heuristico y compresor RLE (vcbrain/vczip)"}
    };
    if (args.size() < 2 || args[1] == "list") {
        std::cout << "[VPM] Repositorio VcOpexOS v6.0:\n";
        for (const auto& [pkg, desc] : repo) {
            std::cout << "  " << (k.paquetes_instalados.count(pkg) ? "[INSTALADO] " : "[DISPONIBLE]")
                      << " " << pkg << " -> " << desc << "\n";
        }
    } else if (args[1] == "install" && args.size() >= 3) {
        if (repo.count(args[2])) {
            k.paquetes_instalados.insert(args[2]);
            guardar_estado_vpm(k);
            std::cout << "[VPM] '" << args[2] << "' instalado.\n";
        } else std::cout << "[VPM] Error: Paquete no encontrado.\n";
    }
}

void procesar_comando(VcKernelState& kernel, const std::string& linea, bool& activo);

void app_vcrun(VcKernelState& kernel, const std::string& script) {
    std::ifstream in(script);
    if (!in) { std::cout << "[VCRUN] Error al abrir '" << script << "'.\n"; return; }
    std::string l; bool dummy = true;
    while (std::getline(in, l)) {
        if (l.empty() || l[0] == '#') continue;
        if (l.rfind("print ", 0) == 0) std::cout << l.substr(6) << "\n";
        else procesar_comando(kernel, l, dummy);
    }
}

void procesar_comando(VcKernelState& kernel, const std::string& linea, bool& activo) {
    std::istringstream iss(linea);
    std::vector<std::string> args;
    std::string tok;
    while (iss >> tok) args.push_back(tok);
    if (args.empty()) return;
    std::string cmd = args[0];

    if (cmd == "exit" || cmd == "shutdown") { cron_activo = false; activo = false; }
    else if (cmd == "help") {
        std::cout << "=== MANUAL VcOpexOS v6.0 (OPEN SOURCE) ===\n"
                  << "  vcbrain <consulta> | vczip <arch> | vcgame\n"
                  << "  vcdash | vchttp | vcnet | vccron\n"
                  << "  vcbuild <arch.cpp> <out> | vcrun_bin <out>\n"
                  << "  vctop | vcdb | vccpu | vcedit | vcrun\n"
                  << "  useradd | login | cifrar | vpm\n"
                  << "  ls | pwd | cd | cat | neofetch | ps | net | geo | calc\n";
    } else if (cmd == "neofetch") mostrar_neofetch(kernel);
    else if (cmd == "vcbrain") app_vcbrain(kernel, linea.size() > 8 ? linea.substr(8) : "resumen");
    else if (cmd == "vczip" && args.size() >= 2) app_vczip(args[1]);
    else if (cmd == "vcgame") app_vcgame();
    else if (cmd == "vcdash") app_vcdash(kernel);
    else if (cmd == "vcnet") app_vcnet(args);
    else if (cmd == "vccron") app_vccron(args);
    else if (cmd == "vchttp") app_vchttp(kernel);
    else if (cmd == "vcbuild" && args.size() >= 3) app_vcbuild(args[1], args[2]);
    else if (cmd == "vcrun_bin" && args.size() >= 2) std::cout << sys_exec(("./" + args[1]).c_str()) << "\n";
    else if (cmd == "clear") std::cout << "\033[2J\033[1;1H";
    else if (cmd == "pwd") std::cout << kernel.ruta_actual << "\n";
    else if (cmd == "ls") {
        std::error_code ec;
        for (const auto& e : fs::directory_iterator(kernel.ruta_actual, ec))
            std::cout << (e.is_directory(ec) ? "[DIR]  " : "[FILE] ") << e.path().filename().string() << "\n";
    } else if (cmd == "cd" && args.size() >= 2) {
        std::error_code ec; fs::path nueva = fs::path(kernel.ruta_actual) / args[1];
        if (fs::exists(nueva, ec) && fs::is_directory(nueva, ec)) { fs::current_path(nueva, ec); kernel.ruta_actual = fs::current_path().string(); }
    } else if (cmd == "cat" && args.size() >= 2) {
        std::ifstream f(args[1]); if (f) std::cout << f.rdbuf() << "\n";
    } else if (cmd == "vcedit" && args.size() >= 2) app_vcedit(args[1]);
    else if (cmd == "vcrun" && args.size() >= 2) app_vcrun(kernel, args[1]);
    else if (cmd == "vctop") app_vctop(kernel);
    else if (cmd == "vcdb") app_vcdb(args);
    else if (cmd == "vccpu") app_vccpu();
    else if (cmd == "useradd" && args.size() >= 3) app_useradd(args[1], args[2]);
    else if (cmd == "login" && args.size() >= 3) app_login(kernel, args[1], args[2]);
    else if (cmd == "cifrar" && args.size() >= 3) {
        std::ifstream in(args[1], std::ios::binary); if (!in) return;
        std::string buf((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()); in.close();
        cifrar_xor_asm(&buf[0], static_cast<long>(buf.size()), args[2][0]);
        std::ofstream out(args[1], std::ios::binary); out.write(buf.data(), buf.size());
        std::cout << "[ASM CRYPTO] XOR aplicado.\n";
    } else if (cmd == "vpm") ejecutar_vpm(kernel, args);
    else if (cmd == "ps") std::cout << sys_exec("ps -eo pid,pcpu,pmem,comm | head -n 12") << "\n";
    else if (cmd == "net") std::cout << "IP Local: " << kernel.ip_local << "\n";
    else if (cmd == "geo") std::cout << std::fixed << std::setprecision(6) << "GPS: " << kernel.lat << ", " << kernel.lon << "\n";
    else if (cmd == "calc" && args.size() >= 4) {
        long a = std::stol(args[1]), b = std::stol(args[3]); char op = args[2][0];
        if (op == '+') std::cout << "[ASM] " << sumar_asm(a, b) << "\n";
        else if (op == '-') std::cout << "[ASM] " << restar_asm(a, b) << "\n";
        else if (op == '*') std::cout << "[ASM] " << multiplicar_asm(a, b) << "\n";
        else if (op == '/') std::cout << (b == 0 ? "Div/0\n" : std::to_string(dividir_asm(a, b)) + "\n");
    } else std::cout << "vcopex: comando desconocido. Escribe 'help'.\n";
}

int main() {
    VcKernelState kernel;
    boot_vcopex(kernel);
    mostrar_neofetch(kernel);
    std::cout << "VcOpexOS v6.0 Open-Source listo. Prueba 'vcbrain resumen', 'vczip README.md' o 'vcgame'.\n";
    std::string linea; bool activo = true;
    while (activo) {
        std::cout << "\033[1;32m[" << kernel.usuario << "@vcopex " << fs::path(kernel.ruta_actual).filename().string() << "]\033[0m# ";
        if (!std::getline(std::cin, linea)) break;
        if (!linea.empty()) procesar_comando(kernel, linea, activo);
    }
    return 0;
}
