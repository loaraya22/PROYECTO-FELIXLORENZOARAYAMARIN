// ArregloDinamico.h
// Arreglo dinámico implementado desde cero (sin std::vector).
// Cuando se llena, crea un arreglo el doble de grande y copia los datos.
#pragma once

template <typename T>
class ArregloDinamico {
private:
    T* datos;        // memoria reservada en el heap
    int cantidad;    // elementos realmente guardados
    int capacidad;   // espacio total reservado

    // Duplica la capacidad: nuevo arreglo, copiar, liberar el viejo.
    void redimensionar() {
        int nuevaCapacidad = capacidad * 2;
        T* nuevo = new T[nuevaCapacidad];
        for (int i = 0; i < cantidad; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCapacidad;
    }

public:
    explicit ArregloDinamico(int capacidadInicial = 4)
        : datos(new T[capacidadInicial]), cantidad(0), capacidad(capacidadInicial) {}

    ~ArregloDinamico() { delete[] datos; }

    // Se prohíbe copiar para evitar liberar la misma memoria dos veces.
    ArregloDinamico(const ArregloDinamico&) = delete;
    ArregloDinamico& operator=(const ArregloDinamico&) = delete;

    void agregar(const T& elemento) {
        if (cantidad == capacidad) redimensionar();
        datos[cantidad++] = elemento;
    }

    T& obtener(int indice) { return datos[indice]; }
    const T& obtener(int indice) const { return datos[indice]; }

    int tamano() const { return cantidad; }
    bool estaVacio() const { return cantidad == 0; }
};
