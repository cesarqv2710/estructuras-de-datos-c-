#pragma once
#include <QMainWindow>
#include "GestorTickets.h"

class QLineEdit;
class QComboBox;
class QTableWidget;
class QLabel;

// Ventana principal de MesaTech.
// La ventana NO contiene logica de la lista: todo pasa por GestorTickets.
class VentanaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    explicit VentanaPrincipal(QWidget* parent = nullptr);

private slots:
    void registrarTicket();
    void buscarTicket();
    void resolverSeleccionado();
    void eliminarSeleccionado();

private:
    void construirInterfaz();
    void refrescarTabla();                 // vuelve a dibujar la tabla recorriendo la lista
    QString codigoSeleccionado() const;    // codigo de la fila elegida ("" si no hay)

    GestorTickets gestor;                  // la lista enlazada

    QLineEdit* txtCodigo = nullptr;
    QLineEdit* txtDescripcion = nullptr;
    QComboBox* cmbPrioridad = nullptr;
    QLineEdit* txtBuscar = nullptr;
    QTableWidget* tabla = nullptr;
    QLabel* lblResumen = nullptr;
};
