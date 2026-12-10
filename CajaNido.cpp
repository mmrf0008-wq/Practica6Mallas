//
// Created by Maitena on 20/11/2026.
//

#include "CajaNido.h"
#include "Arbol.h"

/**
 * @brief Constructor por defecto de la clase CajaNido.
 * Inicializa las coordenadas UTM a (0, 0) y los punteros al árbol y al controlador a nullptr.
 */
CajaNido::CajaNido(): coordenadas(0, 0), itsTree(nullptr), control(nullptr) {
}

/**
 * @brief Constructor parametrizado de la clase CajaNido.
 * @param distrito Nombre del distrito donde se ubica la caja nido.
 * @param barrio Nombre del barrio donde se ubica la caja nido.
 * @param ubicacion Descripción de la ubicación exacta de la caja nido.
 * @param coordenadas Coordenadas UTM de la caja nido.
 * @param itsTree Puntero al árbol en el que está instalada la caja nido (nullptr si no tiene).
 * @param p Puntero al controlador principal ControlParques asociado.
 */
CajaNido::CajaNido(const string &distrito,const string &barrio,const string &ubicacion,const UTM &coordenadas,Arbol *itsTree, ControlParques *p):
                distrito(distrito),barrio(barrio),ubicacion(ubicacion),coordenadas(coordenadas),itsTree(itsTree), control(p) {}

/**
 * @brief Constructor de copia de la clase CajaNido.
 * @param orig Objeto CajaNido original desde el cual se copiarán los atributos (el puntero control se inicializa a nullptr).
 */
CajaNido::CajaNido(const CajaNido &orig):distrito(orig.distrito),barrio(orig.barrio),ubicacion(orig.ubicacion),
                            coordenadas(orig.coordenadas),itsTree(orig.itsTree), control(nullptr) {}

/**
 * @brief Destructor de la clase CajaNido.
 */
CajaNido::~CajaNido() { }

/**
 * @brief Establece el distrito donde se encuentra la caja nido.
 * @param distrito Nuevo nombre de distrito.
 */
void CajaNido::setDistrito(const string &distrito) {
    this->distrito = distrito;
}

/**
 * @brief Obtiene el distrito de la caja nido.
 * @return string Nombre del distrito.
 */
string CajaNido::getDistrito() const {
    return this->distrito;
}

/**
 * @brief Establece el barrio donde se encuentra la caja nido.
 * @param barrio Nuevo nombre de barrio.
 */
void CajaNido::setBarrio(const string &barrio) {
    this->barrio = barrio;
}

/**
 * @brief Obtiene el barrio de la caja nido.
 * @return string Nombre del barrio.
 */
string CajaNido::getBarrio() const {
    return this->barrio;
}

/**
 * @brief Establece la descripción de la ubicación de la caja nido.
 * @param ubicacion Nueva ubicación de la caja nido.
 */
void CajaNido::setUbicacion(const string &ubicacion) {
    this->ubicacion = ubicacion;
}

/**
 * @brief Obtiene la descripción de la ubicación de la caja nido.
 * @return string Ubicación de la caja nido.
 */
string CajaNido::getUbicacion() const {
    return this->ubicacion;
}

/**
 * @brief Asocia un árbol a la caja nido.
 * @param a Puntero al objeto Arbol donde se instala la caja nido.
 */
void CajaNido::setArbol(Arbol *a) {
    this->itsTree = a;
}

/**
 * @brief Obtiene el árbol asociado a la caja nido.
 * @return Arbol* Puntero al árbol en el que se encuentra instalada, o nullptr si no tiene ninguno asignado.
 */
Arbol * CajaNido::getArbol() {
    return itsTree;
}

/**
 * @brief Establece las coordenadas UTM de la caja nido a partir de sus valores X e Y.
 * @param x Coordenada X en proyección UTM.
 * @param y Coordenada Y en proyección UTM.
 */
void CajaNido::setCoordenadas(double x, double y) {
    this->coordenadas = UTM(x,y);
}

/**
 * @brief Obtiene las coordenadas UTM de la caja nido.
 * @return UTM Objeto con las coordenadas de la caja nido.
 */
UTM CajaNido::getCoordenadas() const {
    return coordenadas;
}

/**
 * @brief Comprueba si la caja nido está asociada actualmente a un árbol.
 * @return true Si tiene un árbol asignado (itsTree != nullptr).
 * @return false Si no está asociada a ningún árbol.
 */
bool CajaNido::estaEnArbol() {
    if (itsTree != nullptr) {
        return true;
    }
    return false;
}

/**
 * @brief Sobrecarga del operador de igualdad para comparar dos cajas nido.
 * @param rhs Objeto CajaNido con el que se realiza la comparación.
 * @return true Si todos los atributos (distrito, barrio, ubicación, coordenadas, árbol y controlador) coinciden.
 * @return false En caso contrario.
 */
bool CajaNido::operator==( const CajaNido &rhs) {
    
        return this->distrito == rhs.distrito
               && this->barrio == rhs.barrio
               && this->ubicacion == rhs.ubicacion
               && this->coordenadas == rhs.coordenadas
               && this->itsTree == rhs.itsTree
               && this->control == rhs.control;
    
}


/**
 * @brief Devuelve el árbol más cercano siempre y cuando esté a una distancia menor al umbral indicado.
 * @param distancia Distancia máxima en metros para restringir la búsqueda de árboles.
 * @return Arbol* Puntero al árbol más cercano dentro del radio, o nullptr si no se encuentra ninguno.
 */
Arbol * CajaNido::buscarArbolCercano(float distancia) {
    return nullptr;
}
