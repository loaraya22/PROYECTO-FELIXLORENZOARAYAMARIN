// ArbolBST.h
// Árbol binario de búsqueda de productos, ordenado por CÓDIGO.
// Regla: menores a la izquierda, mayores a la derecha.
#pragma once
#include <iostream>
#include "Producto.h"

struct NodoArbol {
    Producto dato;
    NodoArbol* izquierdo;
    NodoArbol* derecho;
};

class ArbolBST {
private:
    NodoArbol* raiz;

    NodoArbol* insertar(NodoArbol* nodo, const Producto& p, bool& insertado) {
        if (nodo == nullptr) {
            insertado = true;
            return new NodoArbol{p, nullptr, nullptr};
        }
        if (p.codigo < nodo->dato.codigo) nodo->izquierdo = insertar(nodo->izquierdo, p, insertado);
        else if (p.codigo > nodo->dato.codigo) nodo->derecho = insertar(nodo->derecho, p, insertado);
        else insertado = false;   // código repetido: no se inserta
        return nodo;
    }

    void inorden(const NodoArbol* n) const {      // izquierda - raíz - derecha
        if (n == nullptr) return;
        inorden(n->izquierdo); mostrarProducto(n->dato); inorden(n->derecho);
    }
    void preorden(const NodoArbol* n) const {     // raíz - izquierda - derecha
        if (n == nullptr) return;
        mostrarProducto(n->dato); preorden(n->izquierdo); preorden(n->derecho);
    }
    void postorden(const NodoArbol* n) const {    // izquierda - derecha - raíz
        if (n == nullptr) return;
        postorden(n->izquierdo); postorden(n->derecho); mostrarProducto(n->dato);
    }
    void liberar(NodoArbol* n) {
        if (n == nullptr) return;
        liberar(n->izquierdo); liberar(n->derecho); delete n;
    }

public:
    ArbolBST() : raiz(nullptr) {}
    ~ArbolBST() { liberar(raiz); }
    ArbolBST(const ArbolBST&) = delete;
    ArbolBST& operator=(const ArbolBST&) = delete;

    bool estaVacio() const { return raiz == nullptr; }

    bool insertar(const Producto& p) {
        bool insertado = false;
        raiz = insertar(raiz, p, insertado);
        return insertado;
    }

    // Búsqueda iterativa: baja por la izquierda o derecha según el código.
    const Producto* buscar(int codigo) const {
        NodoArbol* actual = raiz;
        while (actual != nullptr) {
            if (codigo == actual->dato.codigo) return &actual->dato;
            actual = (codigo < actual->dato.codigo) ? actual->izquierdo : actual->derecho;
        }
        return nullptr;
    }

    void mostrarInorden() const { inorden(raiz); }
    void mostrarPreorden() const { preorden(raiz); }
    void mostrarPostorden() const { postorden(raiz); }
};
