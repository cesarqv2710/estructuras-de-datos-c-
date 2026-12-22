cmake_minimum_required(VERSION 3.16)
project(MesaTechQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Funciona con Qt 6 (y con Qt 5 si no tienes la 6)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(MesaTechQt
    main.cpp
    VentanaPrincipal.h
    VentanaPrincipal.cpp
    Nodo.h
    GestorTickets.h
    GestorTickets.cpp
)

target_link_libraries(MesaTechQt PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# En Windows: app de ventana, sin consola negra detras
set_target_properties(MesaTechQt PROPERTIES WIN32_EXECUTABLE ON)
