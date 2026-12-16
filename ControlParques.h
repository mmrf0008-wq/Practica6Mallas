//
// Created by almar on 05/10/2026.
//

#ifndef PRACTICA2_EEDD_CONTROLPARQUES_H
#define PRACTICA2_EEDD_CONTROLPARQUES_H
#include <list>
#include <map>
#include <set>
#include <vector>

#include "Parque.h"
#include "ThashArbol.h"
#include "MallaRegular.h"

class CajaNido;

using namespace std;
class ControlParques {
private:
    map<int, Parque> parques; //clave codigo de parque
    map<string, Especie> variantes; //clave codigo especies
    ThashArbol  arboles; //la clave es assetNum
    std::multimap<string, Arbol*> treeName; //clave nombre comun
    vector<CajaNido> nidos;
    MallaRegular<Arbol*> grid;


public:
    ControlParques(const string &nomFichEspecies, const string &nomFichParques,
        const string &nomFiceroArbol, const string &nomFicheroNido, float factorCarga);
    ~ControlParques();

    Parque *buscarParque(const string &nombre);
    vector<Especie>& listadoEspecieSubNombre(const string &cadena);
    map<string,Especie>& getVariantes();
    map<int, Parque>& getparques();
    ThashArbol& getArboles();


    void eliminarParque(const string &nombre);
    vector<Arbol*>* listaArbolesParque(const string &nombre_parque);
    vector<Arbol*>& buscarArbolesRango(const string &asNumMin, const string &asNumMax);

    Arbol *getArbolMasAlto();
    int getTamTreeName();
    bool buscar_tipo_planta(const TipoPlanta &tipo_planta,  vector<TipoPlanta> tipos);
    unsigned int contarEspecies(const string &nombreparque);

    unsigned int contarTipos();

    list<Parque> *listarParqueArbol(string nombre_comun);
    vector<Arbol*> *buscarArbolNombreComun(string nombre_comun);
    vector<Arbol*>* buscarArbolNombreComunComienzo(string ncomun);
    int contarArbolesBarrio(int num_barrio);

    Especie* especieMasComunEnParque(const string &nombreParque);

    list<Arbol *> &buscarArbolesPorEspecieYDistrito(const string &nombreComun, int numDistrito);

    //Practica tabla hash
    Arbol *buscarArbol(const string &asnum);

    set<Arbol *> *arbolesCajaDistrito(const string &ndistrito);
    unsigned int contarCajasEnArbol();

    vector<CajaNido *> *cajasEnDistrito(const string &nbre_distrito);
    static unsigned long djb2(const char* str);
    unsigned int getTamNidos() const;
    void mostrarEstadoTabla();
    void insertarArbolesMalla();
    unsigned int getTamTabla();
    void insertaArbol(const Arbol &ar);


    void asginarNidosArboles();
    CajaNido* getNido(const CajaNido &caja );
    CajaNido* getNido(int i);

    set<Parque *> *parquesConCajaNido();
    MallaRegular<Arbol*>&getGrid();

    void redispersar(unsigned int tam);

    std::multimap<string, Arbol *> get_tree_name() const;

    void borrarArbol(const string &assNum);


    //Práctica de Mallas
    Arbol* buscarArbolCercano(CajaNido &caja, const float &distancia);

    vector<Arbol *> *buscarArbolesRadio(const float &radio, const Arbol &arbol);

    //Métodos Parejas Practica 6
    vector<Arbol *> *crecimientoEspecie(const string &nombreParque, const string &nombreComun, float altura,
                                        float envergadura);
    Arbol *arbolMasAltoParque(const string &nombreParque);
    vector<Arbol *> arbolesAlrededor(Arbol *centro, float radio);
    unsigned int contarEspeciesArboles(const vector<Arbol*> &arboles);

    //Practica Voluntaria
    void dibujarMalla();

};


#endif //PRACTICA2_EEDD_CONTROLPARQUES_H