//
// Created by almar on 02/12/2026.
//

#ifndef PRACTICA6MALLAS_CASILLA_H
#define PRACTICA6MALLAS_CASILLA_H
#include <list>

#include "MallaRegular.h"
using namespace std;

template <class T>
class MallaRegular;

template <class T>
class Casilla {
    list<T> puntos;
public:
    friend class MallaRegular<T>;
    Casilla(): puntos() {}
    void insertar(const T &dato) {
        puntos.push_back(dato);
    }
    T *buscar(const T &dato);
    bool borrar(const T &dato);

};

/**
 * @brief Busca un elemento específico dentro de la lista de puntos de la casilla.
 * @tparam T Tipo de dato almacenado en la casilla (debe soportar el operador de igualdad ==).
 * @param dato Referencia constante al elemento que se desea localizar.
 * @return T* Puntero al elemento encontrado dentro de la lista, o nullptr (0) si no existe.
 */
template<typename T>
T *Casilla<T>::buscar(const T& dato){
    typename list<T>::iterator it;
    it = puntos.begin();
    for (;it != puntos.end(); ++it){
        if (*it == dato)
            return &(*it);
    }
    return 0;
}

/**
 * @brief Elimina la primera ocurrencia de un elemento específico de la lista de la casilla.
 * @tparam T Tipo de dato almacenado en la casilla (debe soportar el operador de igualdad ==).
 * @param dato Referencia constante al elemento que se desea eliminar.
 * @return true Si el elemento fue encontrado y eliminado con éxito.
 * @return false Si el elemento no se encontraba en la casilla.
 */
template<typename T>
bool Casilla<T>::borrar(const T& dato){
    typename list<T>::iterator it;
    it = puntos.begin();
    for (;it != puntos.end(); ++it){
        if (*it == dato) {
            puntos.erase(it);
            return true;
        }
    }
    return false;
}


#endif //PRACTICA6MALLAS_CASILLA_H