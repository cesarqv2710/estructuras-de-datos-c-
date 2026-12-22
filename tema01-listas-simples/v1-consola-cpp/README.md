# v1: Consola (C++)

**MesaTech**, un gestor de tickets de soporte por consola, construido con una **lista enlazada simple escrita desde cero** (sin `std::list` ni `std::vector`). Los tickets se mantienen ordenados por prioridad (Alta, Media, Baja) y, a igual prioridad, por orden de llegada.

Esta es la versión original de práctica del Tema 1. La versión con interfaz gráfica está en [`v2-gui-cpp`](../v2-gui-cpp).

## Estructura del proyecto

| Archivo | Qué contiene |
|---------|--------------|
| `Nodo.h` | El nodo: código, descripción, prioridad, estado y puntero al siguiente |
| `GestorTickets.h` | Declaración de la clase que administra la lista |
| `GestorTickets.cpp` | Implementación de las operaciones de la lista |
| `estructuradedatos.cpp` | `main()`: menú interactivo y validaciones |
| `pruebas.cpp` | Pruebas automatizadas con `assert()` |

## Lo que practiqué

### 1. Punteros, referencias y memoria dinámica
Cada ticket se crea con `new` y se libera con `delete`. La lista guarda solo un puntero al primer nodo (`primero`) y cada nodo apunta al siguiente (`siguiente`), con `nullptr` marcando el final. Las funciones de limpieza de texto reciben `const string&` para usar referencias y evitar copias.

### 2. Creación y conexión de nodos
Un nodo nuevo se enlaza reasignando punteros: `nuevo->siguiente = actual->siguiente;` y luego `actual->siguiente = nuevo;`. El orden de esas dos líneas importa: si se invierte, se pierde el resto de la lista.

### 3. Recorrido, inserción, búsqueda y eliminación
- **Recorrido:** un puntero auxiliar `actual` avanza con `actual = actual->siguiente` hasta llegar a `nullptr` (`listarTickets`, `contarTickets`).
- **Búsqueda:** recorrido lineal comparando el código (`buscarTicket`).
- **Eliminación:** tres casos, el primer nodo, un nodo intermedio o el último. Se usa un puntero `anterior` para reconectar la lista antes de hacer `delete`.

### 4. Inserción ordenada por prioridad
`crearTicket` coloca cada ticket en su posición correcta: si tiene mayor prioridad que el primero, entra al inicio; si no, se recorre hasta el último nodo con prioridad mayor o igual. Usar `>=` hace que los empates conserven el orden de llegada (inserción estable).

### 5. Encapsulación y clases
`GestorTickets` mantiene `primero` y `existeCodigo` como privados. Desde afuera solo se accede a la lista mediante los métodos públicos, así nadie puede romper los enlaces por accidente.

### 6. Constructores, destructores y RAII básico
- El **destructor** recorre la lista y libera todos los nodos, así que la memoria se devuelve sola al terminar el programa.
- El constructor de copia y el operador `=` están deshabilitados con `= delete`, para evitar que dos objetos intenten liberar los mismos nodos (doble `delete`).

### 7. Archivos `.h` y `.cpp`
Las declaraciones están en los `.h` (con `#pragma once`) y la implementación en los `.cpp`, igual que en proyectos reales.

### 8. Menús interactivos y validaciones
- El menú lee con `getline` y acepta solo opciones exactas del 1 al 6, así que rechaza `2abc`, `2.5` o entradas vacías.
- Se limpian los espacios al inicio y al final del texto.
- Se rechazan códigos vacíos o repetidos y prioridades fuera del 1 al 3.
- Si se cierra la entrada (Ctrl+Z / EOF), el programa sale sin colgarse.

### 9. Fundamentos de Big O
*n* es la cantidad de tickets.

| Operación | Tiempo | Por qué |
|-----------|--------|---------|
| `crearTicket` | O(n) | verifica duplicados y busca la posición de inserción |
| `buscarTicket` | O(n) | recorrido lineal |
| `eliminarTicket` | O(n) | hay que encontrar el nodo y su anterior |
| `listarTickets` | O(n) | recorre toda la lista |
| `contarTickets` | O(n) | recorre toda la lista |
| Insertar al inicio | O(1) | solo reasigna punteros, sin recorrer |

### 10. Pruebas automatizadas con `assert()`
`pruebas.cpp` verifica, entre otros casos:
- la lista inicia vacía
- registrar un ticket y rechazar códigos duplicados, vacíos o de solo espacios
- rechazar prioridades fuera del 1 al 3
- buscar tickets existentes e inexistentes
- eliminar el primero, uno intermedio, el último y un código que no existe
- reutilizar el código de un ticket eliminado
- que la lista quede vacía al borrar todo

Las pruebas se ejecutan al iniciar el programa.

## Cómo ejecutarlo

1. Abrir `estructuradedatos.slnx` con **Visual Studio 2022**.
2. Ejecutar con **F5** (o Ctrl+F5 para dejar la consola abierta).

Primero se muestran las pruebas, y luego aparece el menú.

## Limitaciones conocidas
Cosas que corregí en la [v2](../v2-gui-cpp):
- Los métodos de la lista imprimen con `cout`, mezclando la lógica con la interfaz.
- Los métodos de solo lectura no están marcados como `const`.
- No hay forma de marcar un ticket como resuelto.
