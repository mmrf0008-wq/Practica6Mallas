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