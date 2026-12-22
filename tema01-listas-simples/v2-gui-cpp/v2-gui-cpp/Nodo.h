#pragma once
#include <string>

// Nodo de la lista enlazada simple: guarda los datos del ticket
// y un puntero al siguiente nodo.
struct Nodo {
    std::string codigo;
    std::string descripcion;
    int prioridad;      // 1 = Baja, 2 = Media, 3 = Alta
    bool activo;        // true = pendiente, false = resuelto
    Nodo* siguiente;

    Nodo(const std::string& cod, const std::string& desc, int prio)
        : codigo(cod), descripcion(desc), prioridad(prio),
          activo(true), siguiente(nullptr) {}
};
