// Pila.h
// Pila (LIFO) para el historial de operaciones, implementada con nodos.
// La última operación registrada es la primera que se muestra.
#pragma once
#include <iostream>
#include <string>

struct NodoPila {
    std::string dato;
    NodoPila* abajo;   // nodo que quedó debajo
};

class Pila {
private:
    NodoPila* cima;
    int cantidad;

public:
    Pila() : cima(nullptr), cantidad(0) {}
    ~Pila() { std::string x; while (pop(x)) {} }
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    bool estaVacia() const { return cima == nullptr; }

    // Apila: el nuevo nodo pasa a ser la cima.
    void push(const std::string& texto) {
        cima = new NodoPila{texto, cima};
        cantidad++;
    }

    // Desapila la cima.
    bool pop(std::string& salida) {
        if (estaVacia()) return false;
        NodoPila* aEliminar = cima;
        salida = aEliminar->dato;
        cima = cima->abajo;
        delete aEliminar;
        cantidad--;
        return true;
    }

    // Muestra de la cima hacia abajo (lo más reciente primero).
    void mostrar() const {
        std::cout << "HISTORIAL DE OPERACIONES\n";
        if (estaVacia()) { std::cout << "(sin operaciones registradas)\n"; return; }
        int n = 1;
        for (NodoPila* actual = cima; actual != nullptr; actual = actual->abajo)
            std::cout << n++ << ". " << actual->dato << "\n";
    }
};
