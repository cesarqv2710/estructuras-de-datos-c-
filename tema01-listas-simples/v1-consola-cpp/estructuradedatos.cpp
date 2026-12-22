#include <iostream>
#include <string>
#include "GestorTickets.h"

using namespace std;

void ejecutarPruebas();

// Elimina espacios en blanco al inicio y al final del texto
string limpiarEspacios(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

int main() {

    ejecutarPruebas();
    return 0;

    GestorTickets gestor;
    int opcion = 0;
    string opcionTexto;

    do {
        cout << "\n========== MESATECH ==========\n" << endl;
        cout << "1. Registrar ticket" << endl;
        cout << "2. Listar tickets" << endl;
        cout << "3. Buscar ticket" << endl;
        cout << "4. Eliminar ticket" << endl;
        cout << "5. Contar tickets activos" << endl;
        cout << "6. Salir" << endl;
        cout << "\nSeleccione una opcion: ";

        // 1 y 3. Lee la opción con getline() y sale limpiamente si se cierra la consola (EOF / Ctrl+Z)
        if (!getline(cin, opcionTexto)) {
            cout << "\nEntrada cerrada. Saliendo de MesaTech..." << endl;
            break;
        }

        opcionTexto = limpiarEspacios(opcionTexto);

        // 2. Solo acepta exactamente "1" al "6" (rechaza "2abc", "2.5", "9", vacíos, etc.)
        if (opcionTexto == "1" || opcionTexto == "2" || opcionTexto == "3" ||
            opcionTexto == "4" || opcionTexto == "5" || opcionTexto == "6") {
            opcion = stoi(opcionTexto);
        }
        else {
            cout << "[Aviso] Opcion no valida." << endl;
            continue;
        }

        string codigo, descripcion, prioTexto;
        int prioridad = 0;

        switch (opcion) {
        case 1:
            cout << "\nCodigo (ej. MT-001): ";
            if (!getline(cin, codigo)) break;
            codigo = limpiarEspacios(codigo);

            cout << "Descripcion: ";
            if (!getline(cin, descripcion)) break;
            descripcion = limpiarEspacios(descripcion);

            cout << "Prioridad (1: Baja, 2: Media, 3: Alta): ";
            if (!getline(cin, prioTexto)) break;
            prioTexto = limpiarEspacios(prioTexto);

            if (prioTexto == "1" || prioTexto == "2" || prioTexto == "3") {
                prioridad = stoi(prioTexto);
            }
            else {
                cout << "[Error] La prioridad debe ser un numero valido entre 1 y 3." << endl;
                break;
            }

            if (gestor.crearTicket(codigo, descripcion, prioridad)) {
                cout << "[OK] Ticket registrado exitosamente." << endl;
            }
            break;

        case 2:
            gestor.listarTickets();
            break;

        case 3:
            cout << "\nIngrese el codigo a buscar: ";
            if (!getline(cin, codigo)) break;
            codigo = limpiarEspacios(codigo);
            gestor.buscarTicket(codigo);
            break;

        case 4:
            cout << "\nIngrese el codigo a eliminar: ";
            if (!getline(cin, codigo)) break;
            codigo = limpiarEspacios(codigo);
            gestor.eliminarTicket(codigo);
            break;

        case 5:
            cout << endl;
            gestor.contarTickets();
            break;

        case 6:
            cout << "\nSaliendo de MesaTech..." << endl;
            break;
        }

    } while (opcion != 6 && !cin.eof());

    return 0;
}