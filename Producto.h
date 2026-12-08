#pragma once
#include <iostream>
#include <iomanip>
#include <string>

const std::string MONEDA = "CRC ";  

struct Producto {
    int codigo = 0;
    std::string nombre;
    std::string categoria;
    double precio = 0.0;
    bool disponible = true;
};

inline void mostrarProducto(const Producto& p) {
    std::cout << "[" << p.codigo << "] " << p.nombre
              << " | " << p.categoria
              << " | " << MONEDA << std::fixed << std::setprecision(2) << p.precio
              << " | " << (p.disponible ? "Disponible" : "No disponible") << "\n";
}
