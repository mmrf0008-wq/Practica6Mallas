//
// Created by Maitena on 2/12/2026.
//

#ifndef CASILLA_H
#define CASILLA_H


template <typename T>
class Casilla {
private:
	list<T> puntos;
public:
	friend class MallaRegular<T>;
	Casilla(): puntos(){}
	void insertar(const T &dato){puntos.push_back(dato); }
	T* buscar(const T&dato);
	bool borrar (const T& dato);

};

template<typename T>
T * Casilla<T>::buscar(const T &dato) {
	typename list<T>::iterator iterator;
	iterator= this->puntos.begin();
	for(; iterator != this->puntos.end(); iterator++) {
		if(*iterator == dato) {
			return &(*iterator);
		}
	}
}

template<typename T>
bool Casilla<T>::borrar(const T &dato) {
	typename list<T>::iterator iterator;
	iterator = this->puntos.begin();
	for(; iterator != this->puntos.end(); iterator++) {
		if(*iterator == dato) {
			this->puntos.erase(iterator);
			return  true;
		}
	}
	return false;
}


#endif //CASILLA_H
