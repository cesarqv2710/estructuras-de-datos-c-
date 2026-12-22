#include "GestorTickets.h"
#include <ostream>
using namespace std;

GestorTickets::~GestorTickets() {
    while (primero != nullptr) {
        Nodo* temp = primero;
        primero = primero->siguiente;
        delete temp;
    }
}

bool GestorTickets::existeCodigo(const string& codigo) const {
    return buscarTicket(codigo) != nullptr;
}

ResultadoCrear GestorTickets::crearTicket(const string& codigo,
                                          const string& descripcion,
                                          int prioridad) {
    if (codigo.find_first_not_of(' ') == string::npos) return ResultadoCrear::CodigoVacio;
    if (existeCodigo(codigo))                          return ResultadoCrear::CodigoDuplicado;
    if (prioridad < 1 || prioridad > 3)                return ResultadoCrear::PrioridadInvalida;

    Nodo* nuevo = new Nodo(codigo, descripcion, prioridad);

    // Caso 1: lista vacia o el nuevo tiene mayor prioridad que el primero
    if (primero == nullptr || nuevo->prioridad > primero->prioridad) {
        nuevo->siguiente = primero;
        primero = nuevo;
    }
    // Caso 2: buscar el ultimo nodo con prioridad >= a la del nuevo
    else {
        Nodo* actual = primero;
        while (actual->siguiente != nullptr &&
               actual->siguiente->prioridad >= nuevo->prioridad) {
            actual = actual->siguiente;
        }
        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
    }
    total++;
    return ResultadoCrear::Ok;
}

const Nodo* GestorTickets::buscarTicket(const string& codigo) const {
    for (const Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->codigo == codigo) return actual;
    }
    return nullptr;
}

bool GestorTickets::eliminarTicket(const string& codigo) {
    if (primero == nullptr) return false;

    // Caso 1: eliminar el primero
    if (primero->codigo == codigo) {
        Nodo* temp = primero;
        primero = primero->siguiente;
        delete temp;
        total--;
        return true;
    }

    // Caso 2: medio o ultimo (se necesita el nodo anterior)
    Nodo* anterior = primero;
    Nodo* actual = primero->siguiente;
    while (actual != nullptr) {
        if (actual->codigo == codigo) {
            anterior->siguiente = actual->siguiente;
            delete actual;
            total--;
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    return false;
}

bool GestorTickets::resolverTicket(const string& codigo) {
    for (Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->codigo == codigo) {
            if (!actual->activo) return false;   // ya estaba resuelto
            actual->activo = false;
            return true;
        }
    }
    return false;
}

void GestorTickets::listarTickets(ostream& out) const {
    if (primero == nullptr) {
        out << "No hay tickets registrados." << endl;
        return;
    }
    out << "\n=== LISTA DE TICKETS ===" << endl;
    for (const Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        out << "[" << actual->codigo << "] " << actual->descripcion
            << " | Prioridad: " << actual->prioridad
            << " | Estado: " << (actual->activo ? "Activo" : "Resuelto")
            << endl;
    }
    out << "========================\n" << endl;
}

int GestorTickets::contarActivos() const {
    int contador = 0;
    for (const Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->activo) contador++;
    }
    return contador;
}

int GestorTickets::contarTotal() const {
    return total;
}

const Nodo* GestorTickets::obtenerPrimero() const {
    return primero;
}
