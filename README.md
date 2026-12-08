# Sistema de Gestión de Pedidos de una Cafetería

## Integrantes
- Félix Lorenzo Araya Marín

Curso: ISB-08 Organización de Archivos y Estructuras de Datos — Universidad Internacional San Isidro Labrador (UISIL)
Profesor: Ing. Joshua Granados Loría

## Descripción breve
Aplicación de consola en C++ que permite administrar el menú de productos de una cafetería y gestionar los pedidos de los clientes: registro, cola de atención, procesamiento, consulta, historial de operaciones y árbol de productos. En esta ocación no fue necesario conectar el sistema a una Base de Datos, por lo que se hace con la memoría del sistema es cada uso que se haga del mismo. 

## Objetivo del proyecto
Desarrollar un sistema de gestión de pedidos aplicando estructuras de datos implementadas desde cero en C++ (arreglo dinámico, lista enlazada, pila, cola y árbol binario de búsqueda), junto con algoritmos de ordenamiento y búsqueda, y buenas prácticas de programación.

## Lenguaje utilizado
C++ 

## Estructuras de datos y su uso
| Estructura | Archivo | Uso en el sistema |
|---|---|---|
| Arreglo dinámico | `ArregloDinamico.h` | Almacenamiento principal de productos (y registro general de pedidos) |
| Cola (FIFO) | `Cola.h` | Pedidos pendientes |
| Lista enlazada | `ListaEnlazada.h` | Pedidos procesados |
| Pila (LIFO) | `Pila.h` | Historial de operaciones |
| Árbol binario de búsqueda | `ArbolBST.h` | Organización y búsqueda de productos por código |

Algoritmos (`Algoritmos.h`): Insertion Sort (por código, nombre o precio), búsqueda secuencial (nombre/código) y búsqueda binaria (código).

## Requisitos técnicos
- Compilador de C++ con soporte de C++17 (g++ 7 o superior, o MinGW/MSVC equivalente)
- Git (para clonar el repositorio)
- Consola con UTF-8 para ver las tildes (en Windows: `chcp 65001`)

## Instrucciones para clonar el repositorio
```bash
git clone https://github.com/loaraya22/PROYECTO-FELIXLORENZOARAYAMARIN.git
cd PROYECTO-FELIXLORENZOARAYAMARIN
```

## Instrucciones para ejecutar el programa
```bash
g++ -std=c++17 -o cafeteria main.cpp
./cafeteria          # En Windows: cafeteria.exe
```
Sugerencia para probar rápido: opción `1` (Gestión de productos) → `5` (Cargar productos de ejemplo).

## Estructura del proyecto
```
main.cpp            Menú principal y lógica del sistema
Producto.h          Registro de producto
Pedido.h            Registro de pedido y estados
ArregloDinamico.h   Arreglo dinámico genérico
Cola.h              Cola de pedidos pendientes
ListaEnlazada.h     Lista de pedidos procesados
Pila.h              Historial de operaciones
ArbolBST.h          Árbol binario de búsqueda
Algoritmos.h        Ordenamiento y búsquedas
Utilidades.h        Lectura y validación de datos
```

## Declaración de uso de inteligencia artificial
Se realizan los ajustes y desarrollos mediante el lenguaje C++, para poder implementar y hace que el sistema de la cafetería sea funcional para los diferentes usuarios que hagan uso de este. Se realizan las modificaciones y quedan almacenado ademas el docuemto con algunas medidas tecnicas para que quien haga uso del sistema y quiera revisar los cambios realizados. 
