
#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <cstdlib>

inline std::string aMinusculas(std::string texto) {
    for (char& c : texto) c = (char)std::tolower((unsigned char)c);
    return texto;
}


inline std::string recortar(const std::string& t) {
    size_t ini = t.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos) return "";
    size_t fin = t.find_last_not_of(" \t\r\n");
    return t.substr(ini, fin - ini + 1);
}


inline std::string leerLinea(const std::string& mensaje) {
    std::string linea;
    std::cout << mensaje;
    if (!std::getline(std::cin, linea)) {
        std::cout << "\nEntrada finalizada. Saliendo...\n";
        std::exit(0);
    }
    return linea;
}


inline std::string leerTexto(const std::string& mensaje) {
    while (true) {
        std::string t = recortar(leerLinea(mensaje));
        if (!t.empty()) return t;
        std::cout << "  [!] El texto no puede estar vacío.\n";
    }
}

inline int leerEntero(const std::string& mensaje, int minimo, int maximo) {
    while (true) {
        std::istringstream iss(recortar(leerLinea(mensaje)));
        int valor;
        if ((iss >> valor) && (iss >> std::ws).eof()) {
            if (valor >= minimo && valor <= maximo) return valor;
            std::cout << "  [!] Debe estar entre " << minimo << " y " << maximo << ".\n";
        } else {
            std::cout << "  [!] Ingrese un número entero válido.\n";
        }
    }
}

inline double leerDecimalPositivo(const std::string& mensaje) {
    while (true) {
        std::istringstream iss(recortar(leerLinea(mensaje)));
        double valor;
        if ((iss >> valor) && (iss >> std::ws).eof()) {
            if (valor > 0) return valor;
            std::cout << "  [!] Debe ser mayor que cero.\n";
        } else {
            std::cout << "  [!] Ingrese un número válido.\n";
        }
    }
}

inline bool leerSiNo(const std::string& mensaje) {
    while (true) {
        std::string r = aMinusculas(recortar(leerLinea(mensaje + " (s/n): ")));
        if (r == "s" || r == "si" || r == "sí") return true;
        if (r == "n" || r == "no") return false;
        std::cout << "  [!] Responda s o n.\n";
    }
}

inline void pausar() { leerLinea("\nPresione Enter para continuar..."); }
