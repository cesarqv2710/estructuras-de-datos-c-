# v2: Interfaz gráfica (C++ con Qt)

![MesaTech](captura.png)

La misma lista enlazada simple de la v1, ahora con ventana: formulario para registrar,
búsqueda por código, tabla con los tickets, y botones para resolver y eliminar.

## Qué cambió respecto a la v1
- La lógica (`Nodo.h`, `GestorTickets`) ya no imprime nada: devuelve resultados
  (`ResultadoCrear`, `bool`, `const Nodo*`) y la interfaz decide qué mostrar.
- Nuevo `resolverTicket` y contador interno (`contarTotal` en O(1)).
- `const` correcto en los métodos de solo lectura.
- La ventana recorre la lista con `obtenerPrimero()` y `nodo->siguiente`, sin poder modificarla.

## Qué practiqué
- Qt Widgets: layouts, `QTableWidget`, `QMessageBox`, `QStatusBar`
- Señales y slots (`connect`)
- Separar interfaz y lógica

## Cómo ejecutarlo
1. Instalar Qt (Qt Online Installer) con Qt 6 y Qt Creator.
2. Abrir `CMakeLists.txt` con Qt Creator, elegir un kit y pulsar Run.
