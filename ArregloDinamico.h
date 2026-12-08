#pragma once

template <typename T>
class ArregloDinamico {
private:
    T* datos;        
    int cantidad;    
    int capacidad;   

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
