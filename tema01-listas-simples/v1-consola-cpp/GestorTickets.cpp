#include "GestorTickets.h"
#include <iostream>
using namespace std;

GestorTickets::~GestorTickets() {
    while (primero != nullptr) {
        Nodo* temp = primero;
        primero = primero->siguiente;
        delete temp;
    }
}

bool GestorTickets::existeCodigo(string codigo) {
    Nodo* actual = primero;
    while (actual != nullptr) {
        if (actual->codigo == codigo) return true;
        actual = actual->siguiente;
    }
    return false;
}

bool GestorTickets::crearTicket(string codigo, string descripcion, int prioridad) {
    if (codigo.empty() || codigo.find_first_not_of(' ') == string::npos) {
        cout << "[Error] El codigo esta vacio." << endl;
        return false;
    }
    if (existeCodigo(codigo)) {
        cout << "[Error] El codigo '" << codigo << "' ya existe." << endl;
        return false;
    }
    if (prioridad < 1 || prioridad > 3) {
        cout << "[Error] Prioridad invalida." << endl;
        return false;
    }

    Nodo* nuevo = new Nodo;
    nuevo->codigo = codigo;
    nuevo->descripcion = descripcion;
    nuevo->prioridad = prioridad;
    nuevo->activo = true;
    nuevo->siguiente = nullptr;

    if (primero == nullptr || nuevo->prioridad > primero->prioridad) {
        nuevo->siguiente = primero;
        primero = nuevo;
        return true;
    }

    Nodo* actual = primero;
    while (actual->siguiente != nullptr && actual->siguiente->prioridad >= nuevo->prioridad) {
        actual = actual->siguiente;
    }

    nuevo->siguiente = actual->siguiente;
    actual->siguiente = nuevo;
    return true;
}

bool GestorTickets::buscarTicket(string codigo) {
    Nodo* actual = primero;
    while (actual != nullptr) {
        if (actual->codigo == codigo) {
            cout << "\n=== TICKET ENCONTRADO ===" << endl;
            cout << "Codigo:      " << actual->codigo << endl;
            cout << "Descripcion: " << actual->descripcion << endl;
            cout << "Prioridad:   " << actual->prioridad << endl;
            cout << "Estado:      " << (actual->activo ? "Activo" : "Resuelto") << endl;
            cout << "=========================\n" << endl;
            return true;
        }
        actual = actual->siguiente;
    }
    cout << "[Aviso] No se encontro ningun ticket con el codigo '" << codigo << "'." << endl;
    return false;
}

bool GestorTickets::eliminarTicket(string codigo) {
    if (primero == nullptr) {
        cout << "[Aviso] No hay tickets para eliminar." << endl;
        return false;
    }
    if (primero->codigo == codigo) {
        Nodo* temp = primero;
        primero = primero->siguiente;
        delete temp;
        cout << "[OK] Ticket '" << codigo << "' eliminado correctamente." << endl;
        return true;
    }

    Nodo* anterior = primero;
    Nodo* actual = primero->siguiente;
    while (actual != nullptr) {
        if (actual->codigo == codigo) {
            anterior->siguiente = actual->siguiente;
            delete actual;
            cout << "[OK] Ticket '" << codigo << "' eliminado correctamente." << endl;
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }

    cout << "[Error] No se encontro el ticket '" << codigo << "'." << endl;
    return false;
}

void GestorTickets::listarTickets() {
    if (primero == nullptr) {
        cout << "No hay tickets registrados." << endl;
        return;
    }

    Nodo* actual = primero;
    cout << "\n=== LISTA DE TICKETS ===" << endl;
    while (actual != nullptr) {
        cout << "[" << actual->codigo << "] "
            << actual->descripcion
            << " | Prioridad: " << actual->prioridad
            << " | Estado: " << (actual->activo ? "Activo" : "Resuelto")
            << endl;
        actual = actual->siguiente;
    }
    cout << "========================\n" << endl;
}

int GestorTickets::contarTickets() {
    int contador = 0;
    Nodo* actual = primero;
    while (actual != nullptr) {
        if (actual->activo) {
            contador++;
        }
        actual = actual->siguiente;
    }
    cout << "Tickets activos registrados: " << contador << endl;
    return contador;
}