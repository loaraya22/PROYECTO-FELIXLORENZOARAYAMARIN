#pragma once
#include <iostream>
#include <string>

struct NodoPila {
    std::string dato;
    NodoPila* abajo;   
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

    void push(const std::string& texto) {
        cima = new NodoPila{texto, cima};
        cantidad++;
    }

    bool pop(std::string& salida) {
        if (estaVacia()) return false;
        NodoPila* aEliminar = cima;
        salida = aEliminar->dato;
        cima = cima->abajo;
        delete aEliminar;
        cantidad--;
        return true;
    }

    void mostrar() const {
        std::cout << "HISTORIAL DE OPERACIONES\n";
        if (estaVacia()) { std::cout << "(sin operaciones registradas)\n"; return; }
        int n = 1;
        for (NodoPila* actual = cima; actual != nullptr; actual = actual->abajo)
            std::cout << n++ << ". " << actual->dato << "\n";
    }
};
