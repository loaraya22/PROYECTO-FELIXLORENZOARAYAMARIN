// Cola.h
// Cola de pedidos pendientes (FIFO) implementada con nodos enlazados.
// Se inserta por el final y se atiende por el frente.
#pragma once
#include <iostream>
#include "Pedido.h"

struct NodoCola {
    Pedido dato;
    NodoCola* siguiente;
};

class Cola {
private:
    NodoCola* frente;   // primero en salir
    NodoCola* final;    // último en entrar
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

    // Retira el pedido del frente y lo devuelve en 'salida'.
    bool desencolar(Pedido& salida) {
        if (estaVacia()) return false;
        NodoCola* aEliminar = frente;
        salida = aEliminar->dato;
        frente = frente->siguiente;
        if (frente == nullptr) final = nullptr;   // la cola quedó vacía
        delete aEliminar;
        cantidad--;
        return true;
    }

    // Consulta el siguiente pedido sin retirarlo.
    bool verFrente(Pedido& salida) const {
        if (estaVacia()) return false;
        salida = frente->dato;
        return true;
    }

    // Recorre sin modificar. Se muestra en orden de atención.
    void mostrar() const {
        if (estaVacia()) { std::cout << "No hay pedidos pendientes.\n"; return; }
        int posicion = 1;
        for (NodoCola* actual = frente; actual != nullptr; actual = actual->siguiente) {
            std::cout << posicion++ << ". ";
            mostrarPedido(actual->dato);
        }
    }

    // Quita un pedido específico (para cancelaciones), reenlazando los nodos.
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
