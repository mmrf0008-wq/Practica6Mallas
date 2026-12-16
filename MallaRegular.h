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

/**
 * @class MallaRegular
 * @brief Estructura de datos espacial que divide un área bidimensional en una rejilla uniforme de celdas.
 * @tparam T Tipo de dato almacenado en las casillas de la malla (generalmente punteros a objetos con coordenadas).
 */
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
    int tamLog;

    vector<vector<Casilla<T> > > malla;
    Casilla<T> *obtenerCasilla(float x, float y);
public:
    MallaRegular();
    MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int nDiv=500);
    MallaRegular(const MallaRegular &orig);
    ~MallaRegular();

    void insertar(float x, float y, const T &dato);

    vector<T> *buscaRadio(float xCentro, float yCentro, float radio = 10);
    T *buscarCasilla(float x, float y, T &dato);
    bool borrar(float x, float y, const T &dato);
    unsigned int maxElementosPorCelda();
    float promedioElementosPorCelda();

    float get_x_min() const {return xMin;}
    float get_x_max() const {return xMax;}
    float get_y_min() const {return yMin;}
    float get_y_max() const {return yMax;}
};

/**
     * @brief Busca un elemento específico dentro de la casilla correspondiente a las coordenadas dadas.
     * @param x Coordenada X donde buscar.
     * @param y Coordenada Y donde buscar.
     * @param dato Referencia al dato que se desea localizar.
     * @return T* Puntero al elemento encontrado dentro de la casilla, o nullptr si no existe.
     */
template<typename T>
Casilla<T> *MallaRegular<T>::obtenerCasilla (float x, float y){
    int i = (x - xMin) / tamCasillaX;
    int j = (y - yMin) / tamCasillaY;
    return &malla[i][j];
}

/**
     * @brief Constructor por defecto de MallaRegular.
     */
template<class T>
MallaRegular<T>::MallaRegular() {}

/**
     * @brief Constructor parametrizado que inicializa los límites y dimensiones de la malla.
     * @param aXMin Coordenada X mínima del área a cubrir.
     * @param aYMin Coordenada Y mínima del área a cubrir.
     * @param aXMax Coordenada X máxima del área a cubrir.
     * @param aYMax Coordenada Y máxima del área a cubrir.
     * @param nDiv Número de divisiones por eje (por defecto 500).
     */
template<class T>
MallaRegular<T>::MallaRegular(float aXMin, float aYMin, float aXMax, float aYMax, int nDiv): xMin(aXMin-1),yMin(aYMin-1),
                            xMax(aXMax+1),yMax(aYMax+1),nDiv(nDiv) {

    tamCasillaX = (xMax - xMin) / nDiv;
    tamCasillaY = (yMax - yMin) / nDiv;
    malla.insert(malla.begin(),nDiv,vector<Casilla<T>>(nDiv));
}

/**
     * @brief Destructor de la clase MallaRegular.
     */
template<class T>
MallaRegular<T>::~MallaRegular() {}

/**
     * @brief Inserta un nuevo elemento en la casilla correspondiente a sus coordenadas.
     * @param x Coordenada X donde se ubica el dato.
     * @param y Coordenada Y donde se ubica el dato.
     * @param dato Elemento a insertar en la malla.
     * @throws std::out_of_range Si la casilla no existe o supera el límite de 500 elementos.
     */
template<typename T>
void MallaRegular<T>::insertar(float x, float y, const T& dato){
    Casilla<T> *casilla = obtenerCasilla(x,y);
    if (!casilla || casilla->puntos.size() > 500) {
        throw out_of_range("[MallaRegular::insertar]: La casilla ya está completa o no existe");
    }
    this->tamLog++;
    casilla->insertar(dato);
}

/**
     * @brief Busca todos los elementos contenidos dentro de un radio determinado respecto a un punto central.
     * @param xCentro Coordenada X del centro de búsqueda.
     * @param yCentro Coordenada Y del centro de búsqueda.
     * @param radio Radio de búsqueda (por defecto 10).
     * @return vector<T>* Puntero a un vector dinámico con los elementos encontrados dentro del radio.
     * @note El llamador es responsable de liberar la memoria del vector devuelto.
     */
template<class T>
T *MallaRegular<T>::buscarCasilla(float x, float y, T &dato) {
    Casilla<T> *casilla = obtenerCasilla(x,y);
    return casilla->buscar(dato);
}

/**
     * @brief Calcula el número máximo de elementos almacenados en una sola casilla de toda la malla.
     * @return unsigned int Cantidad máxima de elementos encontrados en una celda.
     */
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

/**
     * @brief Calcula el promedio de elementos por celda en toda la malla.
     * @return float Media aritmética de elementos por casilla.
     */
template<class T>
float MallaRegular<T>::promedioElementosPorCelda() {    //Se puede utilizar para comprobar si en cada casilla hay menos de 500 arboles
    float a = ((float)this->tamLog / (float)(nDiv*nDiv));
    return a;
}

/**
     * @brief Elimina un elemento específico de la casilla asociada a las coordenadas dadas.
     * @param x Coordenada X del elemento a borrar.
     * @param y Coordenada Y del elemento a borrar.
     * @param dato Elemento a eliminar.
     * @return true Si el elemento fue encontrado y eliminado con éxito.
     * @return false Si el elemento no se encontraba en la casilla.
     */
template<class T>
bool MallaRegular<T>::borrar(float x, float y, const T &dato) {
    Casilla<T> *casilla = obtenerCasilla(x,y);
    return casilla->borrar(dato);
}

/**
 * @brief Constructor de copia de MallaRegular.
 * @tparam T Tipo de dato almacenado.
 * @param orig Malla original a copiar.
 */
template<class T>
MallaRegular<T>::MallaRegular(const MallaRegular &orig): xMin(orig.xMin-1), xMax(orig.xMax+1), yMin(orig.yMin-1), yMax(orig.yMax+1),
                        tamCasillaX(orig.tamCasillaX), tamCasillaY(orig.tamCasillaY), nDiv(orig.nDiv), malla(orig.malla) {}

/**
     * @brief Busca todos los elementos contenidos dentro de un radio determinado respecto a un punto central.
     * @param xCentro Coordenada X del centro de búsqueda.
     * @param yCentro Coordenada Y del centro de búsqueda.
     * @param radio Radio de búsqueda (por defecto 10).
     * @return vector<T>* Puntero a un vector dinámico con los elementos encontrados dentro del radio.
     * @note El llamador es responsable de liberar la memoria del vector devuelto.
     */
template<class T>
vector<T> *MallaRegular<T>::buscaRadio(float xCentro, float yCentro, float radio) {
    vector<T> *vRango = new vector<T>();

    //Maximo rango de la x
    float rangoXmax = xCentro + radio;
    float rangoXmin = xCentro - radio;

    //rango maximo de la y
    float rangoYmax = yCentro + radio;
    float rangoYmin = yCentro - radio;

    //verificamos que los valores no se salgan de la malla
    if(rangoXmin < this->xMin) rangoXmin = this->xMin;
    if(rangoXmax > this->xMax) rangoXmax = this->xMax;
    if(rangoYmax > this->yMax) rangoYmax = this->yMax;
    if(rangoYmin < this->yMin) rangoYmin = this->yMin;

    //pasamos el rango a indices de casilla
    int iMin = (rangoXmin - xMin) / tamCasillaX;
    int iMax = (rangoXmax - xMin) / tamCasillaX;
    int jMin = (rangoYmin - yMin) / tamCasillaY;
    int jMax = (rangoYmax - yMin) / tamCasillaY;

    //en el borde superior el indice se saldria de la malla
    if(iMax > nDiv - 1) iMax = nDiv - 1;
    if(jMax > nDiv - 1) jMax = nDiv - 1;

    //recorremos todas las casillas del rango
    for(int i = iMin; i <= iMax; i++) {
        for(int j = jMin; j <= jMax; j++) {
            //sacamos las casillas dentro del rango
            Casilla<T> *casilla = &malla[i][j];
            if(!casilla->puntos.empty()) { //casilla valida
                //recorremos los puntos de la casilla
                for(typename list<T>::iterator it = casilla->puntos.begin() ; it != casilla->puntos.end(); it++) {
                    float distancia = UTM(xCentro, yCentro).distancia2( (*it)->getCoordenadas());

                    if(distancia <= radio * radio) {
                        vRango->push_back(*it);
                    }
                }
            }
        }
    }

    return vRango;
}


#endif //PRACTICA6MALLAS_MALLAREGULAR_H
