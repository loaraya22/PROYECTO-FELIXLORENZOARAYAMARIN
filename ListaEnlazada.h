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

    const Pedido* buscar(int numero) const {
        for (NodoLista* actual = cabeza; actual != nullptr; actual = actual->siguiente)
            if (actual->dato.numero == numero) return &actual->dato;
        return nullptr;
    }

    bool eliminar(int numero) {
        NodoLista* anterior = nullptr;
        NodoLista* actual = cabeza;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) return false;          
        if (anterior == nullptr) cabeza = actual->siguiente;   
        else anterior->siguiente = actual->siguiente;          
        delete actual;
        cantidad--;
        return true;
    }
};
