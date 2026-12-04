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
    float xMin;     //tamño real global
    float xMax;
    float yMin;
    float yMax;
    float tamCasillaX; //tam real de cada casilla
    float tamCasillaY;
    int nDiv;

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

template<typename T>
Casilla<T> *MallaRegular<T>::obtenerCasilla (float x, float y){
    int i = (x - xMin) / tamCasillaX;
    int j = (y - yMin) / tamCasillaY;
    return &malla[i][j];
}

template<class T>
MallaRegular<T>::MallaRegular() {}

template<class T>
MallaRegular<T>::MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int nDiv): xMin(aXMin),yMin(aYMin),
                            xMax(aXMax),yMax(aYMax),nDiv(nDiv) {

    tamCasillaX = (xMax - xMin) / nDiv;      //nDiv es el tamaño de la matriz
    tamCasillaY = (yMax - yMin) / nDiv;
    malla.insert(malla.begin(),nDiv,vector<Casilla<T>>(nDiv));
}

template<class T>
MallaRegular<T>::~MallaRegular() {}

template<typename T>
void MallaRegular<T>::insertar(float x, float y, const T& dato){
    Casilla<T> *casilla = obtenerCasilla(x,y);
    if (casilla->puntos.size() > 500) {
        throw out_of_range("[MallaRegular::insertar]: La casilla ya está completa");
    }
    casilla->insertar(dato);
}

template<class T>
T *MallaRegular<T>::buscar(float x, float y) {
    Casilla<T> *casilla = obtenerCasilla(x,y);
    return casilla->buscar();
}

template<class T>
unsigned int MallaRegular<T>::maxElementosPorCelda() {
    int maxElementos = 0;

    for (int i = 0; i < nDiv; i++) {
        for (int j = 0; j < nDiv; j++) {
            if (malla[i][j].puntos.size() > maxElementos) {
                maxElementos = malla[i][j].puntos.size();
            }
        }
    }

    return maxElementos;
}



#endif //PRACTICA6MALLAS_MALLAREGULAR_H
