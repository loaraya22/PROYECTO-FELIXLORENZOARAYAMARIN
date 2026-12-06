// Utilidades.h
// Funciones de apoyo para leer datos del teclado con validación
// y para manejar cadenas. No implementan estructuras de datos.
#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <cstdlib>

// Convierte un texto a minúsculas (para comparar sin importar mayúsculas).
inline std::string aMinusculas(std::string texto) {
    for (char& c : texto) c = (char)std::tolower((unsigned char)c);
    return texto;
}

// Quita espacios al inicio y al final.
inline std::string recortar(const std::string& t) {
    size_t ini = t.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos) return "";
    size_t fin = t.find_last_not_of(" \t\r\n");
    return t.substr(ini, fin - ini + 1);
}

// Lee una línea completa; si se acaba la entrada, termina el programa.
inline std::string leerLinea(const std::string& mensaje) {
    std::string linea;
    std::cout << mensaje;
    if (!std::getline(std::cin, linea)) {
        std::cout << "\nEntrada finalizada. Saliendo...\n";
        std::exit(0);
    }
    return linea;
}

// Lee un texto que no puede quedar vacío.
inline std::string leerTexto(const std::string& mensaje) {
    while (true) {
        std::string t = recortar(leerLinea(mensaje));
        if (!t.empty()) return t;
        std::cout << "  [!] El texto no puede estar vacío.\n";
    }
}

// Lee un entero dentro de [minimo, maximo]; repite hasta que sea válido.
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

// Lee un número decimal mayor que cero.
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

// Pregunta s/n.
inline bool leerSiNo(const std::string& mensaje) {
    while (true) {
        std::string r = aMinusculas(recortar(leerLinea(mensaje + " (s/n): ")));
        if (r == "s" || r == "si" || r == "sí") return true;
        if (r == "n" || r == "no") return false;
        std::cout << "  [!] Responda s o n.\n";
    }
}

inline void pausar() { leerLinea("\nPresione Enter para continuar..."); }
