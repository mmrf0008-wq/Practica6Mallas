//
// Created by almar on 02/12/2026.
//

#ifndef PRACTICA6MALLAS_MALLAREGULAR_H
#define PRACTICA6MALLAS_MALLAREGULAR_H
#include <cmath>
#include <vector>
#include "Casilla.h"
#include "UTM.h"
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
    MallaRegular(const MallaRegular &orig);
    ~MallaRegular();

    void insertar(float x, float y, const T &dato);

    vector<T> *buscaRadio(float xCentro, float yCentro, float radio = 10);
    T *buscarMasCercana(float x, float y, float radio = 10);
    T *buscarCasilla(float x, float y, T &dato);
    bool borrar(float x, float y, const T &dato);
    unsigned int maxElementosPorCelda();
    float promedioElementosPorCelda();

    float get_x_min() const {return xMin;}
    float get_x_max() const {return xMax;}
    float get_y_min() const {return yMin;}
    float get_y_max() const {return yMax;}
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
MallaRegular<T>::MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int nDiv): xMin(aXMin-1),yMin(aYMin-1),
                            xMax(aXMax+1),yMax(aYMax+1),nDiv(nDiv) {

    tamCasillaX = (xMax - xMin) / nDiv;
    tamCasillaY = (yMax - yMin) / nDiv;
    malla.insert(malla.begin(),nDiv,vector<Casilla<T>>(nDiv));
}

template<class T>
MallaRegular<T>::~MallaRegular() {}

template<typename T>
void MallaRegular<T>::insertar(float x, float y, const T& dato){
    Casilla<T> *casilla = obtenerCasilla(x,y);
    if (!casilla || casilla->puntos.size() > 500) {
        throw out_of_range("[MallaRegular::insertar]: La casilla ya está completa o no existe");
    }

    casilla->insertar(dato);
}

template<class T>
T *MallaRegular<T>::buscarCasilla(float x, float y, T &dato) {
    Casilla<T> *casilla = obtenerCasilla(x,y);
    return casilla->buscar(dato);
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

template<class T>
float MallaRegular<T>::promedioElementosPorCelda() {    //Se puede utilizar para comprobar si en cada casilla hay menos de 500 arboles
    float contador=0.0;

    //calculamos cuantas columnas y filas tiene la malla
    float nDivX = (this->xMax - this->xMin ) / this->tamCasillaX;
    float nDivY = (this->yMax - this->yMin) / this->tamCasillaY;
    float totalCasillas = nDivX * nDivY;

    Casilla<T> *c;

    for (float i = this->yMin ; i <= this->yMax; i = i + tamCasillaY) {
        for(float j = this->xMin; j <= this->xMax; j = j + tamCasillaX) {
            c= obtenerCasilla(j,i);
            if(c && c->puntos.size() > 0) {
                contador++;
            }
        }
    }
    return ( contador / totalCasillas);
}

template<class T>
bool MallaRegular<T>::borrar(float x, float y, const T &dato) {
    Casilla<T> *casilla = obtenerCasilla(x,y);
    return casilla->borrar(dato);
}

template<class T>
MallaRegular<T>::MallaRegular(const MallaRegular &orig): xMin(orig.xMin-1), xMax(orig.xMax+1), yMin(orig.yMin-1), yMax(orig.yMax+1),
                        tamCasillaX(orig.tamCasillaX), tamCasillaY(orig.tamCasillaY), nDiv(orig.nDiv), malla(orig.malla) {}

/**
 *
 * @param xCentro
 * @param yCentro
 * @param radio
 * @return devuelve todos los objetos en un radio del punto central dado
 */
template<class T>
vector<T> *MallaRegular<T>::buscaRadio(float xCentro, float yCentro, float radio) {
    vector<T> *vRango = new vector<T>();

    //Maximo rango de la x
    float rangoXmax = xCentro  +radio;
    float rangoXmin = xCentro - radio;

    //rango maximo de la y
    float rangoYmax = yCentro + radio;
    float rangoYmin = yCentro - radio;

    //verificamos que los valores no se salgan de la malla
    if(rangoXmin < this->xMin) rangoXmin = this->xMin;
    if(rangoXmax > this->xMax) rangoXmax = this->xMax;
    if(rangoYmax > this->yMax) rangoYmax = this->yMax;
    if(rangoYmin < this->yMin) rangoYmin = this->yMin;

    //recorremos los puntos segun el tam de las casillas
    for(float i= rangoXmin; i <= rangoXmax; i += tamCasillaX) {
        for(float j = rangoYmin; j <= rangoYmax; j += tamCasillaY) {
            //sacamos las casillas dentro del rango
            Casilla<T> *casilla = obtenerCasilla(i,j);
            if(casilla && !casilla->puntos.empty()) { //casilla valida
                //recorremos los puntos de la casilla
                for(typename list<T>::iterator it = casilla->puntos.begin() ; it != casilla->puntos.end(); it++) {
                    float distancia = UTM(xCentro, yCentro).distancia2( (*it)->getCoordenadas());

                    if(distancia <= radio) {
                        vRango->push_back(*it);
                    }
                }
            }
        }
    }

    return vRango;
}


#endif //PRACTICA6MALLAS_MALLAREGULAR_H
