#include <iostream>
#include <cassert>
#include "GestorTickets.h"

using namespace std;

void ejecutarPruebas() {
    cout << "=== EJECUTANDO PRUEBAS AUTOMATIZADAS ===" << endl;

    GestorTickets gestor;

    // Prueba 1: la lista inicia vacia
    assert(gestor.contarTickets() == 0);

    // Prueba 2: registrar un ticket
    bool registrado = gestor.crearTicket("MT-001", "Sin Internet", 3);
    assert(registrado == true);
    assert(gestor.contarTickets() == 1);

    // Prueba 3: rechazar codigo duplicado
    bool duplicado = gestor.crearTicket("MT-001", "Ticket repetido", 2);
    assert(duplicado == false);
    assert(gestor.contarTickets() == 1);

    // Prueba 4: no dejar pasar prioridad fuera del 1 al 3
    bool prioInvalidaAlta = gestor.crearTicket("MT-002", "Prioridad muy alta", 4);
    assert(prioInvalidaAlta == false);

    bool prioInvalidaBaja = gestor.crearTicket("MT-003", "Prioridad muy baja", 0);
    assert(prioInvalidaBaja == false);
    assert(gestor.contarTickets() == 1);

    // Prueba 5: buscar ticket existente e inexistente
    bool encontrado = gestor.buscarTicket("MT-001");
    assert(encontrado == true);

    bool noEncontrado = gestor.buscarTicket("MT-999");
    assert(noEncontrado == false);

    // Prueba 6: eliminar ticket existente disminuye el contador
    bool eliminado = gestor.eliminarTicket("MT-001");
    assert(eliminado == true);
    assert(gestor.contarTickets() == 0);

    // Extra: intentar eliminar un ticket que no existe no afecta el contador
    bool noEliminado = gestor.eliminarTicket("MT-999");
    assert(noEliminado == false);
    assert(gestor.contarTickets() == 0);

    // Prueba 7: eliminar el ultimo ticket y dejar la lista vacia
    GestorTickets gestorCola;

    bool r1 = gestorCola.crearTicket("MT-010", "Ticket primero", 3);
    assert(r1 == true);

    bool r2 = gestorCola.crearTicket("MT-020", "Ticket ultimo", 1);
    assert(r2 == true);

    assert(gestorCola.contarTickets() == 2);

    // Elimina el ultimo nodo (MT-020, prioridad 1)
    bool e1 = gestorCola.eliminarTicket("MT-020");
    assert(e1 == true);
    assert(gestorCola.contarTickets() == 1);
    assert(gestorCola.buscarTicket("MT-020") == false);

    // Elimina el unico restante (MT-010) y comprueba que la lista queda vacia
    bool e2 = gestorCola.eliminarTicket("MT-010");
    assert(e2 == true);
    assert(gestorCola.contarTickets() == 0);
    assert(gestorCola.buscarTicket("MT-010") == false);

    GestorTickets gestorExtra;

    // Registra tres tickets: MT-001, MT-002 y MT-003
    bool t1 = gestorExtra.crearTicket("MT-001", "Falla en red", 1);
    assert(t1 == true);

    bool t2 = gestorExtra.crearTicket("MT-002", "Error de impresion", 2);
    assert(t2 == true);

    bool t3 = gestorExtra.crearTicket("MT-003", "Consulta general", 3);
    assert(t3 == true);

    // Comprueba que haya 3 tickets.
    assert(gestorExtra.contarTickets() == 3);

    // Elimina MT-002 (nodo intermedio).
    bool elimMedio = gestorExtra.eliminarTicket("MT-002");
    assert(elimMedio == true);

    // Comprueba que haya 2 tickets y que MT-002 ya no exista.
    assert(gestorExtra.contarTickets() == 2);
    bool existeMedio = gestorExtra.buscarTicket("MT-002");
    assert(existeMedio == false);

    // Prueba: rechazar codigo vacio y solo espacios
    int totalAntes = gestorExtra.contarTickets();

    bool codigoVacio = gestorExtra.crearTicket("", "Ticket sin codigo", 2);
    assert(codigoVacio == false);
    assert(gestorExtra.contarTickets() == totalAntes);

    bool codigoEspacios = gestorExtra.crearTicket("   ", "Solo espacios", 2);
    assert(codigoEspacios == false);
    assert(gestorExtra.contarTickets() == totalAntes);

    // Prueba: reutilizar el codigo de un ticket eliminado
    int totalAntesReuso = gestorExtra.contarTickets();

    bool reRegistrado = gestorExtra.crearTicket("MT-002", "Ticket nuevo con mismo codigo", 1);
    assert(reRegistrado == true);
    assert(gestorExtra.contarTickets() == totalAntesReuso + 1);

    bool existeDeNuevo = gestorExtra.buscarTicket("MT-002");
    assert(existeDeNuevo == true);

    cout << "[OK] Todas las pruebas assert() pasaron correctamente." << endl;
}