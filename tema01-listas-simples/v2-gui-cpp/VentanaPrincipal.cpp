#include "VentanaPrincipal.h"

#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

VentanaPrincipal::VentanaPrincipal(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MesaTech - Gestor de tickets");
    resize(820, 540);
    construirInterfaz();
    refrescarTabla();
}

void VentanaPrincipal::construirInterfaz() {
    auto* central = new QWidget(this);
    auto* layoutPrincipal = new QVBoxLayout(central);

    // ---------- Formulario de registro ----------
    auto* grupoRegistro = new QGroupBox("Registrar ticket", central);
    auto* layoutRegistro = new QHBoxLayout(grupoRegistro);

    txtCodigo = new QLineEdit(grupoRegistro);
    txtCodigo->setObjectName("txtCodigo");
    txtCodigo->setPlaceholderText("Codigo (ej. MT-001)");
    txtCodigo->setMaximumWidth(160);

    txtDescripcion = new QLineEdit(grupoRegistro);
    txtDescripcion->setObjectName("txtDescripcion");
    txtDescripcion->setPlaceholderText("Descripcion del problema");

    cmbPrioridad = new QComboBox(grupoRegistro);
    cmbPrioridad->setObjectName("cmbPrioridad");
    cmbPrioridad->addItem("Baja", 1);
    cmbPrioridad->addItem("Media", 2);
    cmbPrioridad->addItem("Alta", 3);
    cmbPrioridad->setCurrentIndex(1);

    auto* btnRegistrar = new QPushButton("Registrar", grupoRegistro);
    btnRegistrar->setObjectName("btnRegistrar");

    layoutRegistro->addWidget(txtCodigo);
    layoutRegistro->addWidget(txtDescripcion, 1);
    layoutRegistro->addWidget(cmbPrioridad);
    layoutRegistro->addWidget(btnRegistrar);

    // ---------- Barra de busqueda ----------
    auto* layoutBusqueda = new QHBoxLayout();
    txtBuscar = new QLineEdit(central);
    txtBuscar->setObjectName("txtBuscar");
    txtBuscar->setPlaceholderText("Buscar ticket por codigo...");
    auto* btnBuscar = new QPushButton("Buscar", central);
    btnBuscar->setObjectName("btnBuscar");
    layoutBusqueda->addWidget(txtBuscar, 1);
    layoutBusqueda->addWidget(btnBuscar);

    // ---------- Tabla ----------
    tabla = new QTableWidget(0, 4, central);
    tabla->setObjectName("tabla");
    tabla->setHorizontalHeaderLabels({"Codigo", "Descripcion", "Prioridad", "Estado"});
    tabla->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla->setSelectionMode(QAbstractItemView::SingleSelection);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->verticalHeader()->setVisible(false);
    tabla->horizontalHeader()->setStretchLastSection(true);
    tabla->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    // ---------- Acciones sobre el ticket elegido ----------
    auto* layoutAcciones = new QHBoxLayout();
    auto* btnResolver = new QPushButton("Marcar como resuelto", central);
    btnResolver->setObjectName("btnResolver");
    auto* btnEliminar = new QPushButton("Eliminar", central);
    btnEliminar->setObjectName("btnEliminar");
    lblResumen = new QLabel(central);
    lblResumen->setObjectName("lblResumen");
    layoutAcciones->addWidget(btnResolver);
    layoutAcciones->addWidget(btnEliminar);
    layoutAcciones->addStretch(1);
    layoutAcciones->addWidget(lblResumen);

    layoutPrincipal->addWidget(grupoRegistro);
    layoutPrincipal->addLayout(layoutBusqueda);
    layoutPrincipal->addWidget(tabla, 1);
    layoutPrincipal->addLayout(layoutAcciones);
    setCentralWidget(central);

    // ---------- Conexiones (senal -> slot) ----------
    connect(btnRegistrar, &QPushButton::clicked, this, &VentanaPrincipal::registrarTicket);
    connect(txtDescripcion, &QLineEdit::returnPressed, this, &VentanaPrincipal::registrarTicket);
    connect(btnBuscar, &QPushButton::clicked, this, &VentanaPrincipal::buscarTicket);
    connect(txtBuscar, &QLineEdit::returnPressed, this, &VentanaPrincipal::buscarTicket);
    connect(btnResolver, &QPushButton::clicked, this, &VentanaPrincipal::resolverSeleccionado);
    connect(btnEliminar, &QPushButton::clicked, this, &VentanaPrincipal::eliminarSeleccionado);
}

void VentanaPrincipal::refrescarTabla() {
    tabla->setRowCount(0);

    // Recorrido de la lista enlazada: nodo -> siguiente -> siguiente...
    for (const Nodo* n = gestor.obtenerPrimero(); n != nullptr; n = n->siguiente) {
        int fila = tabla->rowCount();
        tabla->insertRow(fila);

        const char* textoPrioridad = (n->prioridad == 3) ? "Alta"
                                   : (n->prioridad == 2) ? "Media" : "Baja";

        tabla->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(n->codigo)));
        tabla->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(n->descripcion)));
        tabla->setItem(fila, 2, new QTableWidgetItem(textoPrioridad));
        tabla->setItem(fila, 3, new QTableWidgetItem(n->activo ? "Activo" : "Resuelto"));

        if (!n->activo) {   // resueltos en gris
            for (int c = 0; c < 4; ++c)
                tabla->item(fila, c)->setForeground(QBrush(QColor(130, 130, 130)));
        }
    }

    lblResumen->setText(QString("Activos: %1 de %2")
                            .arg(gestor.contarActivos())
                            .arg(gestor.contarTotal()));
}

QString VentanaPrincipal::codigoSeleccionado() const {
    const int fila = tabla->currentRow();
    if (fila < 0) return QString();
    return tabla->item(fila, 0)->text();
}

void VentanaPrincipal::registrarTicket() {
    const QString codigo = txtCodigo->text().trimmed();
    const QString descripcion = txtDescripcion->text().trimmed();
    const int prioridad = cmbPrioridad->currentData().toInt();

    switch (gestor.crearTicket(codigo.toStdString(), descripcion.toStdString(), prioridad)) {
    case ResultadoCrear::Ok:
        statusBar()->showMessage("Ticket " + codigo + " registrado.", 4000);
        txtCodigo->clear();
        txtDescripcion->clear();
        txtCodigo->setFocus();
        refrescarTabla();
        break;
    case ResultadoCrear::CodigoVacio:
        QMessageBox::warning(this, "Dato faltante", "Escribe un codigo para el ticket.");
        txtCodigo->setFocus();
        break;
    case ResultadoCrear::CodigoDuplicado:
        QMessageBox::warning(this, "Codigo repetido",
                             "Ya existe un ticket con el codigo '" + codigo + "'.");
        txtCodigo->setFocus();
        break;
    case ResultadoCrear::PrioridadInvalida:
        QMessageBox::warning(this, "Prioridad invalida", "Elige una prioridad valida.");
        break;
    }
}

void VentanaPrincipal::buscarTicket() {
    const QString codigo = txtBuscar->text().trimmed();
    if (codigo.isEmpty()) {
        statusBar()->showMessage("Escribe un codigo para buscar.", 3000);
        return;
    }

    if (gestor.buscarTicket(codigo.toStdString()) == nullptr) {
        QMessageBox::information(this, "Sin resultados",
                                 "No se encontro el ticket '" + codigo + "'.");
        return;
    }

    // Selecciona en la tabla la fila que tiene ese codigo
    for (int fila = 0; fila < tabla->rowCount(); ++fila) {
        if (tabla->item(fila, 0)->text() == codigo) {
            tabla->selectRow(fila);
            tabla->scrollToItem(tabla->item(fila, 0));
            statusBar()->showMessage("Ticket " + codigo + " encontrado.", 3000);
            return;
        }
    }
}

void VentanaPrincipal::resolverSeleccionado() {
    const QString codigo = codigoSeleccionado();
    if (codigo.isEmpty()) {
        statusBar()->showMessage("Selecciona un ticket de la tabla.", 3000);
        return;
    }
    if (gestor.resolverTicket(codigo.toStdString())) {
        statusBar()->showMessage("Ticket " + codigo + " marcado como resuelto.", 4000);
        refrescarTabla();
    } else {
        statusBar()->showMessage("Ese ticket ya estaba resuelto.", 3000);
    }
}

void VentanaPrincipal::eliminarSeleccionado() {
    const QString codigo = codigoSeleccionado();
    if (codigo.isEmpty()) {
        statusBar()->showMessage("Selecciona un ticket de la tabla.", 3000);
        return;
    }

    const auto respuesta = QMessageBox::question(
        this, "Eliminar ticket", "Eliminar el ticket '" + codigo + "'?");
    if (respuesta != QMessageBox::Yes) return;

    if (gestor.eliminarTicket(codigo.toStdString())) {
        statusBar()->showMessage("Ticket " + codigo + " eliminado.", 4000);
        refrescarTabla();
    }
}
