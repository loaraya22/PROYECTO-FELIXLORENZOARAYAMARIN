// Pedido.h
// Registro de un pedido realizado por un cliente.
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "Producto.h"

// Estados posibles de un pedido
const std::string ESTADO_PENDIENTE = "Pendiente";
const std::string ESTADO_ENTREGADO = "Entregado";
const std::string ESTADO_CANCELADO = "Cancelado";

struct Pedido {
    int numero = 0;
    std::string cliente;
    int codigoProducto = 0;
    std::string nombreProducto;
    int cantidad = 0;
    double precioUnitario = 0.0;
    double total = 0.0;          // cantidad * precioUnitario (se calcula al registrar)
    std::string estado;
};

inline void mostrarPedido(const Pedido& p) {
    std::cout << "Pedido #" << p.numero
              << " | Cliente: " << p.cliente
              << " | " << p.cantidad << " x " << p.nombreProducto
              << " (" << MONEDA << std::fixed << std::setprecision(2) << p.precioUnitario << ")"
              << " | Total: " << MONEDA << p.total
              << " | Estado: " << p.estado << "\n";
}
