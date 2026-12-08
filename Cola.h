#pragma once
#include <iostream>
#include "Pedido.h"

struct NodoCola {
    Pedido dato;
    NodoCola* siguiente;
};

class Cola {
private:
    NodoCola* frente;   
    NodoCola* final;    
    int cantidad;

public:
    Cola() : frente(nullptr), final(nullptr), cantidad(0) {}

    ~Cola() {
        Pedido descartado;
        while (desencolar(descartado)) {}
    }
    Cola(const Cola&) = delete;
    Cola& operator=(const Cola&) = delete;

    bool estaVacia() const { return frente == nullptr; }
    int tamano() const { return cantidad; }

    // Agrega al final de la cola.
    void encolar(const Pedido& p) {
        NodoCola* nuevo = new NodoCola{p, nullptr};
        if (estaVacia()) frente = nuevo;
        else final->siguiente = nuevo;
        final = nuevo;
        cantidad++;
    }

    bool desencolar(Pedido& salida) {
        if (estaVacia()) return false;
        NodoCola* aEliminar = frente;
        salida = aEliminar->dato;
        frente = frente->siguiente;
        if (frente == nullptr) final = nullptr;  
        delete aEliminar;
        cantidad--;
        return true;
    }

    bool verFrente(Pedido& salida) const {
        if (estaVacia()) return false;
        salida = frente->dato;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) { std::cout << "No hay pedidos pendientes.\n"; return; }
        int posicion = 1;
        for (NodoCola* actual = frente; actual != nullptr; actual = actual->siguiente) {
            std::cout << posicion++ << ". ";
            mostrarPedido(actual->dato);
        }
    }

    bool eliminarPorNumero(int numero, Pedido& eliminado) {
        NodoCola* anterior = nullptr;
        NodoCola* actual = frente;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) return false;
        if (anterior == nullptr) frente = actual->siguiente;
        else anterior->siguiente = actual->siguiente;
        if (actual == final) final = anterior;
        eliminado = actual->dato;
        delete actual;
        cantidad--;
        return true;
    }
};
