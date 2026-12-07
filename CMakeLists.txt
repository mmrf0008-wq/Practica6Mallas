cmake_minimum_required(VERSION 3.29)
project(Practica6Mallas)

set(CMAKE_CXX_STANDARD 20)

add_executable(Practica6Mallas main.cpp
        MallaRegular.h
        Casilla.h
        ControlParques.h
        CajaNido.cpp
        ControlParques.cpp
        UTM.cpp
        ThashArbol.cpp
        Parque.cpp
        LectorCSV.cpp
        Especie.cpp
        Arbol.cpp)
