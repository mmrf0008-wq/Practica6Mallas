//
// Created by Maitena on 2/12/2026.
//

#ifndef MALLAREGULAR_H
#define MALLAREGULAR_H
#include "Casilla.h"


template<typename T>
class MallaRegular {
	float xMin, yMin, xMax, yMax;
	float tamCasillax, tamCasillaY;

	vector<vector<Casilla<T>>> mr;

	Casilla<T> * obtenerCasilla(float x, float y);
public:
	MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int aNDiv );

	void insertar(float x, float y, const T&dato);
	T*buscar (float x, float y , const T&dato);
	bool borrar(float x , float y, const T&dato);

	vector<T>& buscarRadio(float xcentro, float ycentro, float radio=10);
	T& buscarMasCercana(float x, float y);
	unsigned maxElementosPorCelda();
	float promedioElementosPorCelda();
};

template<typename T>
MallaRegular<T>::MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int aNDiv) {
	xMax = aXMax; xMin = aXMin; yMax = aYMax; yMin = aYMin;

	tamCasillax = (xMax - xMin) / aNDiv;
	tamCasillay = (yMax - yMin) / aNDiv;

	mr.insert(mr.begin(), aNDiv, vector<Casilla<T>>(aNDiv));
}

template<typename T>
void MallaRegular<T>::insertar(float x, float y, const T &dato) {
	Casilla<T> *c = obtenerCasilla(x,y);
	c->insertar(dato);
}

template<typename T>
T * MallaRegular<T>::buscar(float x, float y, const T &dato) {
	Casilla<T> * c = obtenerCasilla(x,y);
	return c->buscar(dato);
}

template<typename T>
bool MallaRegular<T>::borrar(float x, float y, const T &dato) {
	Casilla<T> *c = obtenerCasilla(x,y);
	return c->borrar(dato);
}

template<typename T>
Casilla<T> * MallaRegular<T>::obtenerCasilla(float x, float y) {
	int i = (x - xMin) / tamCasillax;
	int j = (y - yMin) /tamCasillaY;

	return &mir[i][j];
}

vector<T>& MallaRegular<T>::buscarRadio(float xcentro, float ycentro, float radio=10) {
	
}


#endif //MALLAREGULAR_H
