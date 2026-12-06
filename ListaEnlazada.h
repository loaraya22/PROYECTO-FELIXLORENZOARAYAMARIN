// ListaEnlazada.h
// Lista simplemente enlazada para los pedidos ya procesados.
#pragma once
#include <iostream>
#include "Pedido.h"

struct NodoLista {
    Pedido dato;
    NodoLista* siguiente;
};

class ListaEnlazada {
private:
    NodoLista* cabeza;
    int cantidad;

public:
    ListaEnlazada() : cabeza(nullptr), cantidad(0) {}

    ~ListaEnlazada() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }
    ListaEnlazada(const ListaEnlazada&) = delete;
    ListaEnlazada& operator=(const ListaEnlazada&) = delete;

    bool estaVacia() const { return cabeza == nullptr; }

    // Agrega al final (recorre hasta el último nodo).
    void agregar(const Pedido& p) {
        NodoLista* nuevo = new NodoLista{p, nullptr};
        if (cabeza == nullptr) {
            cabeza = nuevo;
        } else {
            NodoLista* actual = cabeza;
            while (actual->siguiente != nullptr) actual = actual->siguiente;
            actual->siguiente = nuevo;
        }
        cantidad++;
    }

    void mostrar() const {
        if (estaVacia()) { std::cout << "No hay pedidos procesados.\n"; return; }
        for (NodoLista* actual = cabeza; actual != nullptr; actual = actual->siguiente)
            mostrarPedido(actual->dato);
    }

    // Devuelve un puntero al pedido o nullptr si no existe.
    const Pedido* buscar(int numero) const {
        for (NodoLista* actual = cabeza; actual != nullptr; actual = actual->siguiente)
            if (actual->dato.numero == numero) return &actual->dato;
        return nullptr;
    }

    // Elimina modificando los enlaces: el nodo anterior "salta" al eliminado.
    bool eliminar(int numero) {
        NodoLista* anterior = nullptr;
        NodoLista* actual = cabeza;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) return false;           // no existe
        if (anterior == nullptr) cabeza = actual->siguiente;   // era la cabeza
        else anterior->siguiente = actual->siguiente;          // era intermedio o último
        delete actual;
        cantidad--;
        return true;
    }
};
