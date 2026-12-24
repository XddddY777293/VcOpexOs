#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <filesystem>
#include <cstdio>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysctl.h>

namespace fs = std::filesystem;

extern "C" long sumar_asm(long a, long b);
extern "C" long restar_asm(long a, long b);
extern "C" long multiplicar_asm(long a, long b);
extern "C" long dividir_asm(long a, long b);
extern "C" double distancia_km_asm(double lat1, double lon1, double lat2, double lon2, double factor_km);
extern "C" unsigned long long leer_ciclos_cpu_asm();
extern "C" long sumar_arreglo_asm(const long* arr, long cantidad);
extern "C" void obtener_vendor_cpu_asm(char* buffer_13);
extern "C" void cifrar_xor_asm(char* datos, long longitud, char clave);
extern "C" unsigned long long hash_password_asm(const char* str);
extern "C" bool obtener_gps_exacto_mac(double* lat, double* lon, double* acc);

struct VcKernelState {
    std::string usuario, rol, host, cpu_modelo, cpu_vendor, ip_local, ruta_actual;
    int nucleos = 0, procesos = 0;
    double ram_gb = 0.0, disco_gb = 0.0;
    unsigned long long ciclos_asm = 0;
    double lat = 0.0, lon = 0.0, acc = 0.0;
    std::set<std::string> paquetes_instalados;
    std::vector<std::string> historial_comandos;
};

inline std::string sys_exec(const char* cmd) {
    std::string res;
    FILE* p = popen(cmd, "r");
    if (!p) return "";
    char buf[256];
    while (fgets(buf, sizeof(buf), p)) res += buf;
    pclose(p);
    while (!res.empty() && (res.back() == '\n' || res.back() == '\r')) res.pop_back();
    return res;
}

inline void guardar_estado_vpm(const VcKernelState& k) {
    std::ofstream f(".vcopex_pkgs");
    for (const auto& p : k.paquetes_instalados) f << p << "\n";
}

inline void boot_vcopex(VcKernelState& k) {
    char* u = getlogin();
    k.usuario = u ? u : "root";
    k.rol = "ADMIN";
    struct utsname sys;
    if (uname(&sys) == 0) k.host = sys.nodename;
    k.ruta_actual = fs::current_path().string();

    char vendor[16] = {0};
    obtener_vendor_cpu_asm(vendor);
    k.cpu_vendor = vendor;

    char cpu[256]; size_t clen = sizeof(cpu);
    k.cpu_modelo = (sysctlbyname("machdep.cpu.brand_string", &cpu, &clen, nullptr, 0) == 0) ? cpu : "x86_64 CPU";
    size_t nlen = sizeof(k.nucleos);
    sysctlbyname("hw.ncpu", &k.nucleos, &nlen, nullptr, 0);
    uint64_t mem = 0; size_t mlen = sizeof(mem);
    if (sysctlbyname("hw.memsize", &mem, &mlen, nullptr, 0) == 0) k.ram_gb = mem / 1073741824.0;

    k.ip_local = sys_exec("ipconfig getifaddr en0");
    if (k.ip_local.empty()) k.ip_local = "127.0.0.1";
    std::string ps = sys_exec("ps -A | wc -l");
    k.procesos = ps.empty() ? 0 : std::stoi(ps);

    std::error_code ec;
    auto sp = fs::space(k.ruta_actual, ec);
    if (!ec) k.disco_gb = sp.available / 1073741824.0;

    unsigned long long t0 = leer_ciclos_cpu_asm();
    volatile long ac = 0;
    for (long i = 1; i <= 100000; ++i) ac = sumar_asm(ac, i);
    k.ciclos_asm = leer_ciclos_cpu_asm() - t0;

    obtener_gps_exacto_mac(&k.lat, &k.lon, &k.acc);

    k.paquetes_instalados = {"vc-base", "asm-math", "geo-core"};
    std::ifstream f(".vcopex_pkgs");
    std::string pkg;
    while (std::getline(f, pkg)) if (!pkg.empty()) k.paquetes_instalados.insert(pkg);
}
