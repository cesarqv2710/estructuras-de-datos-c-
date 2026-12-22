#pragma once
#include <string>
#include "Nodo.h"

class GestorTickets {
private:
    Nodo* primero = nullptr;
    bool existeCodigo(std::string codigo);

public:
    GestorTickets() = default;
    ~GestorTickets();

    GestorTickets(const GestorTickets&) = delete;
    GestorTickets& operator=(const GestorTickets&) = delete;

    bool crearTicket(std::string codigo, std::string descripcion, int prioridad);
    bool buscarTicket(std::string codigo);
    bool eliminarTicket(std::string codigo);
    void listarTickets();
    int contarTickets();
};