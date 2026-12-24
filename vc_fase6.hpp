#pragma once
#include "vc_fase5.hpp"

extern "C" long comprimir_rle_asm(const char* entrada, long len, char* salida);
extern "C" unsigned long long xorshift64_asm(unsigned long long seed);

inline void app_vczip(const std::string& archivo) {
    std::ifstream in(archivo, std::ios::binary);
    if (!in) { std::cout << "[VCZIP] Error: Archivo '" << archivo << "' no encontrado.\n"; return; }
    std::string raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();
    if (raw.empty()) { std::cout << "[VCZIP] Archivo vacio.\n"; return; }

    std::vector<char> out_buf(raw.size() * 2 + 16, 0);
    long comp_len = comprimir_rle_asm(raw.data(), static_cast<long>(raw.size()), out_buf.data());

    std::string destino = archivo + ".vcz";
    std::ofstream out(destino, std::ios::binary);
    out.write(out_buf.data(), comp_len);
    out.close();

    double ratio = 100.0 * (1.0 - (static_cast<double>(comp_len) / raw.size()));
    std::cout << "[VCZIP ASM] Comprimido '" << archivo << "' -> '" << destino << "'\n"
              << "  Original: " << raw.size() << " bytes | Comprimido: " << comp_len
              << " bytes | Ahorro: " << std::fixed << std::setprecision(1) << ratio << "%\n";
}

inline void app_vcbrain(const VcKernelState& k, const std::string& pregunta) {
    std::cout << "\n[VCBRAIN - MOTOR HEURISTICO LOCAL DE VCOPEX-OS]\n";
    long total_lineas = 0, total_archivos = 0;
    std::vector<long> pesos;
    std::error_code ec;

    for (const auto& e : fs::directory_iterator(k.ruta_actual, ec)) {
        if (!e.is_regular_file(ec)) continue;
        total_archivos++;
        pesos.push_back(static_cast<long>(e.file_size(ec)));
        std::string ext = e.path().extension().string();
        if (ext == ".cpp" || ext == ".hpp" || ext == ".asm" || ext == ".mm" || ext == ".vc") {
            std::ifstream f(e.path());
            std::string l;
            while (std::getline(f, l)) total_lineas++;
        }
    }
    long bytes_totales = pesos.empty() ? 0 : sumar_arreglo_asm(pesos.data(), static_cast<long>(pesos.size()));

    std::string q = pregunta;
    std::transform(q.begin(), q.end(), q.begin(), ::tolower);

    if (q.find("codigo") != std::string::npos || q.find("proyecto") != std::string::npos || q.find("resumen") != std::string::npos) {
        std::cout << "-> Analisis de Arquitectura: Tu kernel cuenta con " << total_archivos
                  << " archivos en disco (" << bytes_totales << " bytes sumados en ASM) y "
                  << total_lineas << " lineas puras de codigo fuente.\n";
        std::cout << "-> Eficiencia de Silicio: Ejecutando sobre " << k.cpu_vendor << " con "
                  << k.ciclos_asm << " ciclos por cada 100k operaciones nativas.\n";
    } else if (!q.empty()) {
        std::cout << "-> Buscando coincidencias semanticas para '" << pregunta << "' en tus archivos...\n";
        int hits = 0;
        for (const auto& e : fs::directory_iterator(k.ruta_actual, ec)) {
            if (!e.is_regular_file(ec)) continue;
            std::ifstream f(e.path());
            std::string l;
            int num_l = 0;
            while (std::getline(f, l)) {
                num_l++;
                if (l.find(pregunta) != std::string::npos && hits < 5) {
                    std::cout << "   [" << e.path().filename().string() << ":" << num_l << "] " << l << "\n";
                    hits++;
                }
            }
        }
        if (hits == 0) std::cout << "   Sin coincidencias exactas. Prueba: 'vcbrain resumen del proyecto'.\n";
    }
}

inline void app_vcgame() {
    std::cout << "\n=== VCGAME: SPACE DODGE x86_64 (Impulsado por XORSHIFT64 ASM) ===\n";
    std::cout << "Controles: 'a' (izquierda), 'd' (derecha), 's' (mantener), 'q' (salir)\n";
    unsigned long long seed = leer_ciclos_cpu_asm() | 1ULL;
    int nave = 5;
    long score = 0;

    while (true) {
        seed = xorshift64_asm(seed);
        int asteroide = static_cast<int>(seed % 11);

        std::cout << "\n[SCORE ASM: " << score << "]  |";
        for (int i = 0; i < 11; ++i) {
            if (i == nave && i == asteroide) std::cout << "X";
            else if (i == nave) std::cout << "A";
            else if (i == asteroide) std::cout << "*";
            else std::cout << ".";
        }
        std::cout << "|  Movimiento (a/d/s/q): ";
        char mov;
        if (!(std::cin >> mov)) break;
        if (mov == 'q' || mov == 'Q') break;
        if ((mov == 'a' || mov == 'A') && nave > 0) nave--;
        if ((mov == 'd' || mov == 'D') && nave < 10) nave++;

        if (nave == asteroide) {
            std::cout << "\n[IMPACTO] Nave destruida en columna " << nave << ". Puntuacion final ASM: " << score << "\n";
            break;
        }
        score = sumar_asm(score, 100);
    }
    std::cin.ignore(10000, '\n');
}
