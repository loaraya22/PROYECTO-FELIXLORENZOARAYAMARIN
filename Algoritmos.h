// Algoritmos.h
// Ordenamiento (Insertion Sort) y búsquedas (secuencial y binaria)
// implementados a mano sobre el arreglo dinámico de productos.
#pragma once
#include "ArregloDinamico.h"
#include "Producto.h"
#include "Utilidades.h"

// ---------- Criterios de comparación ----------
inline bool menorPorCodigo(const Producto& a, const Producto& b) { return a.codigo < b.codigo; }
inline bool menorPorNombre(const Producto& a, const Producto& b) {
    return aMinusculas(a.nombre) < aMinusculas(b.nombre);
}
inline bool menorPorPrecio(const Producto& a, const Producto& b) { return a.precio < b.precio; }

// ---------- Ordenamiento: Insertion Sort ----------
// Toma cada elemento y lo "inserta" en su lugar dentro de la parte ya ordenada.
// Recibe el criterio como puntero a función, así sirve para código, nombre o precio.
inline void ordenarInsercion(ArregloDinamico<Producto>& arr,
                             bool (*menorQue)(const Producto&, const Producto&)) {
    for (int i = 1; i < arr.tamano(); i++) {
        Producto clave = arr.obtener(i);
        int j = i - 1;
        while (j >= 0 && menorQue(clave, arr.obtener(j))) {
            arr.obtener(j + 1) = arr.obtener(j);   // desplaza a la derecha
            j--;
        }
        arr.obtener(j + 1) = clave;
    }
}

// ---------- Verificación previa para la búsqueda binaria ----------
inline bool estaOrdenadoPorCodigo(const ArregloDinamico<Producto>& arr) {
    for (int i = 1; i < arr.tamano(); i++)
        if (arr.obtener(i).codigo < arr.obtener(i - 1).codigo) return false;
    return true;
}

// ---------- Búsqueda secuencial ----------
// Recorre uno por uno. Devuelve la posición o -1 si no existe.
inline int busquedaSecuencialCodigo(const ArregloDinamico<Producto>& arr, int codigo) {
    for (int i = 0; i < arr.tamano(); i++)
        if (arr.obtener(i).codigo == codigo) return i;
    return -1;
}

inline int busquedaSecuencialNombre(const ArregloDinamico<Producto>& arr, const std::string& nombre) {
    std::string buscado = aMinusculas(nombre);
    for (int i = 0; i < arr.tamano(); i++)
        if (aMinusculas(arr.obtener(i).nombre) == buscado) return i;
    return -1;
}

// ---------- Búsqueda binaria (por código) ----------
// REQUIERE que el arreglo esté ordenado por código.
// Compara con el elemento del medio y descarta la mitad que no sirve.
inline int busquedaBinariaCodigo(const ArregloDinamico<Producto>& arr, int codigo) {
    int inicio = 0, fin = arr.tamano() - 1;
    while (inicio <= fin) {
        int medio = inicio + (fin - inicio) / 2;
        int actual = arr.obtener(medio).codigo;
        if (actual == codigo) return medio;
        if (codigo < actual) fin = medio - 1;
        else inicio = medio + 1;
    }
    return -1;
}
