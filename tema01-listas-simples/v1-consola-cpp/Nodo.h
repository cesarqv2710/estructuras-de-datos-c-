#pragma once
#include <string>

struct Nodo {
    std::string codigo;
    std::string descripcion;
    int prioridad;
    bool activo;
    Nodo* siguiente;
};