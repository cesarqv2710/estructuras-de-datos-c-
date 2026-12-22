#pragma once
#include <iosfwd>
#include <string>
#include "Nodo.h"

enum class ResultadoCrear {
    Ok,
    CodigoVacio,
    CodigoDuplicado,
    PrioridadInvalida
};

// Lista enlazada simple de tickets, ordenada por prioridad (3 -> 1).
// A igual prioridad, se respeta el orden de llegada.
//
// Complejidad (n = cantidad de tickets):
//   crearTicket     O(n)  verifica duplicados + busca la posicion de insercion
//   buscarTicket    O(n)
//   eliminarTicket  O(n)
//   resolverTicket  O(n)
//   listarTickets   O(n)
//   contarActivos   O(n)
//   contarTotal     O(1)  se mantiene un contador interno
class GestorTickets {
private:
    Nodo* primero = nullptr;
    int total = 0;

    bool existeCodigo(const std::string& codigo) const;

public:
    GestorTickets() = default;
    ~GestorTickets();

    // La lista maneja memoria dinamica: se prohibe copiar para evitar
    // dos objetos que liberen los mismos nodos (doble delete).
    GestorTickets(const GestorTickets&) = delete;
    GestorTickets& operator=(const GestorTickets&) = delete;

    ResultadoCrear crearTicket(const std::string& codigo,
                               const std::string& descripcion,
                               int prioridad);
    const Nodo* buscarTicket(const std::string& codigo) const;  // nullptr si no existe
    bool eliminarTicket(const std::string& codigo);
    bool resolverTicket(const std::string& codigo);
    void listarTickets(std::ostream& out) const;
    int contarActivos() const;
    int contarTotal() const;

    // Acceso de solo lectura al primer nodo, para que la interfaz
    // recorra la lista (nodo->siguiente) sin poder modificarla.
    const Nodo* obtenerPrimero() const;
};
