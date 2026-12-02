//
// Created by almar on 02/12/2026.
//

#ifndef PRACTICA6MALLAS_MALLAREGULAR_H
#define PRACTICA6MALLAS_MALLAREGULAR_H
#include <vector>
#include "Casilla.h"
using namespace std;

template <class T>
class MallaRegular {
private:
    float xMin;
    float xMax;
    float yMin;
    float yMax;
    float tamCasillaX;
    float tamCasillaY;

    vector<vector<Casilla<T> > > malla;
    Casilla<T> *obtenerCasilla(float x, float y);
public:
    MallaRegular();
    MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int nDiv);
    ~MallaRegular();

    void insertar(float x, float y, const T &dato);
    vector<T> buscaRadio(float xCentro, float yCentro, float radio = 10);
    T *buscarMasCercana(float x, float y, float radio = 10);
    T *buscar (float x, float y);
    bool borrar(float x, float y, const T &dato);
    unsigned int maxElementosPorCelda();
    float promedioElementosPorCelda();

};

template<class T>
MallaRegular<T>::MallaRegular() {
}

template<class T>
MallaRegular<T>::~MallaRegular() {
}


#endif //PRACTICA6MALLAS_MALLAREGULAR_H
