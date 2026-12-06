// PROYECTO-FELIXLORENZOARAYAMARIN.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>   // para configurar la consola en UTF-8 (tildes)
#endif
#include "Utilidades.h"
#include "Producto.h"
#include "Pedido.h"
#include "ArregloDinamico.h"
#include "ListaEnlazada.h"
#include "Pila.h"
#include "Cola.h"
#include "ArbolBST.h"
#include "Algoritmos.h"

using namespace std;

// Agrupa todas las estructuras del sistema para pasarlas a las funciones.
struct Sistema {
    ArregloDinamico<Producto> productos;
    ArregloDinamico<Pedido> todosLosPedidos;   // registro general (para consultas por número/estado)
    Cola pendientes;
    ListaEnlazada procesados;
    Pila historial;
    ArbolBST arbol;
    int siguientePedido = 101;                 // número consecutivo de pedidos
};

// ====================== PRODUCTOS ======================

// Inserta en el arreglo y en el árbol, y deja constancia en el historial.
bool registrarProducto(Sistema& s, const Producto& p) {
    if (busquedaSecuencialCodigo(s.productos, p.codigo) != -1) return false;
    s.productos.agregar(p);
    s.arbol.insertar(p);
    s.historial.push("Producto #" + to_string(p.codigo) + " agregado");
    return true;
}

void agregarProducto(Sistema& s) {
    cout << "\n--- Agregar producto ---\n";
    Producto p;
    while (true) {
        p.codigo = leerEntero("Código (entero positivo): ", 1, 999999);
        if (busquedaSecuencialCodigo(s.productos, p.codigo) == -1) break;
        cout << "  [!] Ya existe un producto con ese código.\n";
    }
    p.nombre = leerTexto("Nombre: ");
    p.categoria = leerTexto("Categoría: ");
    p.precio = leerDecimalPositivo("Precio: ");
    p.disponible = leerSiNo("¿Está disponible?");
    registrarProducto(s, p);
    cout << "Producto agregado correctamente.\n";
}

void mostrarProductos(const Sistema& s) {
    cout << "\n--- Productos registrados (" << s.productos.tamano() << ") ---\n";
    if (s.productos.estaVacio()) { cout << "No hay productos registrados.\n"; return; }
    for (int i = 0; i < s.productos.tamano(); i++) mostrarProducto(s.productos.obtener(i));
}

void consultarProducto(Sistema& s) {
    cout << "\n--- Consultar producto ---\n"
        << "1. Búsqueda secuencial por nombre\n"
        << "2. Búsqueda secuencial por código\n"
        << "3. Búsqueda binaria por código\n";
    int op = leerEntero("Seleccione: ", 1, 3);
    int pos = -1;
    if (op == 1) {
        pos = busquedaSecuencialNombre(s.productos, leerTexto("Nombre a buscar: "));
    }
    else if (op == 2) {
        pos = busquedaSecuencialCodigo(s.productos, leerEntero("Código a buscar: ", 1, 999999));
    }
    else {
        // La búsqueda binaria exige datos ordenados por el criterio de búsqueda (código).
        if (!estaOrdenadoPorCodigo(s.productos)) {
            ordenarInsercion(s.productos, menorPorCodigo);
            cout << "(Los productos se ordenaron por código antes de la búsqueda binaria)\n";
        }
        pos = busquedaBinariaCodigo(s.productos, leerEntero("Código a buscar: ", 1, 999999));
    }
    if (pos == -1) cout << "Producto no encontrado.\n";
    else { cout << "Producto encontrado en la posición " << pos << ":\n"; mostrarProducto(s.productos.obtener(pos)); }
}

void ordenarYListar(Sistema& s) {
    if (s.productos.estaVacio()) { cout << "No hay productos para ordenar.\n"; return; }
    cout << "\n--- Ordenar productos ---\n1. Por código\n2. Por nombre\n3. Por precio\n";
    int op = leerEntero("Criterio: ", 1, 3);
    if (op == 1) ordenarInsercion(s.productos, menorPorCodigo);
    else if (op == 2) ordenarInsercion(s.productos, menorPorNombre);
    else ordenarInsercion(s.productos, menorPorPrecio);
    mostrarProductos(s);
}

void cargarEjemplos(Sistema& s) {
    // Datos de ejemplo (en desorden a propósito, para probar ordenamiento y árbol).
    struct Dato { int c; const char* n; const char* cat; double p; };
    Dato ejemplos[] = {
        {103, "Café americano", "Bebidas calientes", 1200}, {101, "Cappuccino", "Bebidas calientes", 1800},
        {105, "Latte", "Bebidas calientes", 1900},          {102, "Té", "Bebidas calientes", 1000},
        {107, "Refresco", "Bebidas frías", 1100},           {106, "Sándwich", "Comida", 2500},
        {108, "Repostería", "Postres", 1500},               {104, "Batido", "Bebidas frías", 2200} };
    int nuevos = 0;
    for (const Dato& d : ejemplos) {
        Producto p; p.codigo = d.c; p.nombre = d.n; p.categoria = d.cat; p.precio = d.p; p.disponible = true;
        if (registrarProducto(s, p)) nuevos++;
    }
    cout << nuevos << " productos de ejemplo cargados.\n";
}

void menuProductos(Sistema& s) {
    while (true) {
        cout << "\n=== GESTIÓN DE PRODUCTOS ===\n"
            << "1. Agregar producto\n2. Mostrar productos\n3. Consultar producto (buscar)\n"
            << "4. Ordenar y listar\n5. Cargar productos de ejemplo\n6. Volver\n";
        int op = leerEntero("Seleccione una opción: ", 1, 6);
        if (op == 6) return;
        if (op == 1) agregarProducto(s);
        else if (op == 2) mostrarProductos(s);
        else if (op == 3) consultarProducto(s);
        else if (op == 4) ordenarYListar(s);
        else cargarEjemplos(s);
        pausar();
    }
}

// ====================== PEDIDOS ======================

void registrarPedido(Sistema& s) {
    cout << "\n--- Registrar pedido ---\n";
    if (s.productos.estaVacio()) { cout << "Primero debe registrar productos.\n"; return; }
    mostrarProductos(s);

    string cliente = leerTexto("\nNombre del cliente: ");
    int codigo = leerEntero("Código del producto: ", 1, 999999);

    // El producto se localiza con el árbol binario de búsqueda.
    const Producto* prod = s.arbol.buscar(codigo);
    if (prod == nullptr) { cout << "  [!] No existe un producto con ese código.\n"; return; }
    if (!prod->disponible) { cout << "  [!] El producto no está disponible.\n"; return; }

    int cantidad = leerEntero("Cantidad: ", 1, 100);

    Pedido p;
    p.numero = s.siguientePedido++;
    p.cliente = cliente;
    p.codigoProducto = prod->codigo;
    p.nombreProducto = prod->nombre;
    p.cantidad = cantidad;
    p.precioUnitario = prod->precio;
    p.total = cantidad * prod->precio;          // cálculo automático del total
    p.estado = ESTADO_PENDIENTE;

    s.todosLosPedidos.agregar(p);
    s.pendientes.encolar(p);                    // entra al final de la cola (FIFO)
    s.historial.push("Pedido #" + to_string(p.numero) + " registrado");

    cout << "\nPedido registrado y agregado a la cola:\n";
    mostrarPedido(p);
}

// Busca un pedido en el registro general. Devuelve la posición o -1.
int buscarPedidoGeneral(const Sistema& s, int numero) {
    for (int i = 0; i < s.todosLosPedidos.tamano(); i++)
        if (s.todosLosPedidos.obtener(i).numero == numero) return i;
    return -1;
}

void cambiarEstadoGeneral(Sistema& s, int numero, const string& estado) {
    int pos = buscarPedidoGeneral(s, numero);
    if (pos != -1) s.todosLosPedidos.obtener(pos).estado = estado;
}

void menuPendientes(Sistema& s) {
    while (true) {
        cout << "\n=== PEDIDOS PENDIENTES ===\n"
            << "1. Ver pedidos pendientes\n2. Ver siguiente pedido por atender\n"
            << "3. Cancelar un pedido pendiente\n4. Volver\n";
        int op = leerEntero("Seleccione una opción: ", 1, 4);
        if (op == 4) return;
        if (op == 1) {
            cout << "\nPedidos pendientes (orden de atención):\n";
            s.pendientes.mostrar();
        }
        else if (op == 2) {
            Pedido p;
            if (s.pendientes.verFrente(p)) { cout << "Siguiente por atender:\n"; mostrarPedido(p); }
            else cout << "No hay pedidos pendientes.\n";
        }
        else {
            if (s.pendientes.estaVacia()) { cout << "No hay pedidos pendientes.\n"; }
            else {
                int num = leerEntero("Número de pedido a cancelar: ", 1, 999999);
                Pedido p;
                if (s.pendientes.eliminarPorNumero(num, p)) {
                    cambiarEstadoGeneral(s, num, ESTADO_CANCELADO);
                    s.historial.push("Pedido #" + to_string(num) + " cancelado");
                    cout << "Pedido #" << num << " cancelado.\n";
                }
                else cout << "Ese pedido no está en la cola de pendientes.\n";
            }
        }
        pausar();
    }
}

void procesarPedido(Sistema& s) {
    cout << "\n--- Procesar pedido ---\n";
    Pedido p;
    // 1. Identificar el siguiente pedido de la cola
    if (!s.pendientes.verFrente(p)) { cout << "No hay pedidos pendientes por procesar.\n"; return; }
    cout << "Pedidos en cola antes de procesar:\n";
    s.pendientes.mostrar();
    // 2. Mostrar la información del pedido
    cout << "\nAtendiendo el siguiente pedido:\n";
    mostrarPedido(p);
    // 3. Cambiar su estado a "Entregado"
    p.estado = ESTADO_ENTREGADO;
    cambiarEstadoGeneral(s, p.numero, ESTADO_ENTREGADO);
    // 4. Retirarlo de la cola de pendientes
    Pedido retirado;
    s.pendientes.desencolar(retirado);
    s.procesados.agregar(p);                    // pasa a la lista enlazada de procesados
    // 5. Registrar la operación en el historial
    s.historial.push("Pedido #" + to_string(p.numero) + " entregado");

    cout << "\nPedido #" << p.numero << " entregado.\nPedidos que siguen en cola:\n";
    s.pendientes.mostrar();
}

void menuConsultas(Sistema& s) {
    while (true) {
        cout << "\n=== CONSULTA DE PEDIDOS ===\n"
            << "1. Mostrar todos los pedidos\n2. Buscar pedido por número\n"
            << "3. Consultar estado de un pedido\n4. Mostrar pedidos procesados\n"
            << "5. Mostrar pedidos pendientes\n6. Buscar pedido procesado (lista enlazada)\n"
            << "7. Eliminar pedido procesado\n8. Volver\n";
        int op = leerEntero("Seleccione una opción: ", 1, 8);
        if (op == 8) return;
        if (op == 1) {
            if (s.todosLosPedidos.estaVacio()) cout << "No hay pedidos registrados.\n";
            for (int i = 0; i < s.todosLosPedidos.tamano(); i++) mostrarPedido(s.todosLosPedidos.obtener(i));
        }
        else if (op == 2 || op == 3) {
            int pos = buscarPedidoGeneral(s, leerEntero("Número de pedido: ", 1, 999999));
            if (pos == -1) cout << "Pedido no encontrado.\n";
            else if (op == 2) mostrarPedido(s.todosLosPedidos.obtener(pos));
            else cout << "Estado del pedido #" << s.todosLosPedidos.obtener(pos).numero
                << ": " << s.todosLosPedidos.obtener(pos).estado << "\n";
        }
        else if (op == 4) {
            cout << "Pedidos procesados:\n"; s.procesados.mostrar();
        }
        else if (op == 5) {
            cout << "Pedidos pendientes:\n"; s.pendientes.mostrar();
        }
        else if (op == 6) {
            const Pedido* p = s.procesados.buscar(leerEntero("Número de pedido: ", 1, 999999));
            if (p == nullptr) cout << "Ese pedido no está en la lista de procesados.\n";
            else mostrarPedido(*p);
        }
        else {
            int num = leerEntero("Número de pedido procesado a eliminar: ", 1, 999999);
            if (s.procesados.eliminar(num)) {
                s.historial.push("Pedido #" + to_string(num) + " eliminado de procesados");
                cout << "Pedido eliminado de la lista de procesados.\n";
            }
            else cout << "Ese pedido no está en la lista de procesados.\n";
        }
        pausar();
    }
}

// ====================== ÁRBOL ======================

void menuArbol(Sistema& s) {
    while (true) {
        cout << "\n=== ÁRBOL DE PRODUCTOS (BST por código) ===\n"
            << "1. Recorrido inorden (ordenado por código)\n2. Recorrido preorden\n"
            << "3. Recorrido postorden\n4. Buscar producto en el árbol\n5. Volver\n";
        int op = leerEntero("Seleccione una opción: ", 1, 5);
        if (op == 5) return;
        if (s.arbol.estaVacio()) { cout << "El árbol está vacío. Registre productos primero.\n"; pausar(); continue; }
        if (op == 1) s.arbol.mostrarInorden();
        else if (op == 2) s.arbol.mostrarPreorden();
        else if (op == 3) s.arbol.mostrarPostorden();
        else {
            const Producto* p = s.arbol.buscar(leerEntero("Código a buscar: ", 1, 999999));
            if (p == nullptr) cout << "Producto no encontrado en el árbol.\n";
            else mostrarProducto(*p);
        }
        pausar();
    }
}

// ====================== MENÚ PRINCIPAL ======================

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // muestra bien tildes y eñes
    SetConsoleCP(CP_UTF8);
#endif
    Sistema sistema;
    while (true) {
        cout << "\n========================================\n"
            << "     SISTEMA DE GESTIÓN DE CAFETERÍA\n"
            << "========================================\n"
            << "1. Gestión de productos\n2. Registrar pedido\n3. Ver pedidos pendientes\n"
            << "4. Procesar pedido\n5. Consultar pedidos\n6. Historial de operaciones\n"
            << "7. Árbol de productos\n8. Salir\n";
        int op = leerEntero("Seleccione una opción: ", 1, 8);
        switch (op) {
        case 1: menuProductos(sistema); break;
        case 2: registrarPedido(sistema); pausar(); break;
        case 3: menuPendientes(sistema); break;
        case 4: procesarPedido(sistema); pausar(); break;
        case 5: menuConsultas(sistema); break;
        case 6: cout << "\n"; sistema.historial.mostrar(); pausar(); break;
        case 7: menuArbol(sistema); break;
        case 8: cout << "¡Hasta pronto!\n"; return 0;
        }
    }
}


