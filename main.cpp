
#include <windows.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "CajaNido.h"
#include "MallaRegular.h"
#include "ControlParques.h"
#ifdef _WIN32
#endif

using namespace std;

//Rutas de los archivos
const string RUTA_ESPECIES = "./data/arbolado-especies.csv";
const string RUTA_PARQUES = "./data/parques.csv";
const string RUTA_ARBOLES = "./data/arboladoMadrid.csv";
const string RUTA_CAJAS_NIDO = "./data/cajas-nido.csv";

void mostrarCoordenadas(const UTM &coord) {
    cout << fixed << setprecision(3) << "(" << coord.getx() << ", " << coord.gety() << ")"
            << defaultfloat << setprecision(6);
}

/**
 * @brief Muestra el antes y el después de los 10 primeros árboles de crecimientoEspecie()
 * @param antes copia de los árboles con sus datos antes del cambio
 */
void mostrarCrecimiento(ControlParques &control, const string &nbreComun, vector<Arbol*> *antes) {
    cout << "\t" << nbreComun << ": " << antes->size() << " ejemplares actualizados" << endl;
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < antes->size() && i < 10; ++i) {
        Arbol *viejo = (*antes)[i];
        Arbol *nuevo = control.buscarArbol(viejo->getAssetNum());
        cout << "\t\t" << viejo->getAssetNum()
                << "   altura: " << viejo->get_altura() << " -> " << nuevo->get_altura()
                << "   perímetro: " << viejo->getPerimetro() << " -> " << nuevo->getPerimetro() << endl;
    }
    cout << defaultfloat << setprecision(6);
}

void programaPrueba1(ControlParques &control) {

    cout << "Programa de prueba 1" << endl;

    cout << "************Metrica de la malla************" << endl;
    cout << "Max x : " << control.getGrid().get_x_max() << endl;
    cout << "Min x: "  <<control.getGrid().get_x_min() << endl;
    cout << "Max y: "  <<control.getGrid().get_y_max() << endl;
    cout << "Min y: "  <<control.getGrid().get_y_min() << endl;

    cout << "Promedio de elementos por celda " << control.getGrid().promedioElementosPorCelda() << endl;
    cout << "Maximo de elementos por celda " << control.getGrid().maxElementosPorCelda() << endl;

    cout << "************************************************" << endl;

    cout << "Total especies leidas "<<  control.getVariantes().size() << endl;
    cout << "Total arboles leidos " << control.getTamTreeName() << endl;
    cout << "Total parques leidos " << control.getparques().size() << endl;
    cout << "Total nidos leidos " << control.getTamNidos() << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        ControlParques control(
            RUTA_ESPECIES,
            RUTA_PARQUES,
            RUTA_ARBOLES,
            RUTA_CAJAS_NIDO, 0.65);


        programaPrueba1(control);

        //Ejercicio practica 5
        {
            cout << "\nEJERCICIOS PRÁCTICA 5" << endl;
            cout << "APARTADO 1: ÁRBOLES CON CAJA NIDO EN EL DISTRITO CENTRO\n";
            const string DISTRITO = "CENTRO";
            set<Arbol *> *arbolesConCaja = control.arbolesCajaDistrito(DISTRITO);
            cout << "\tÁrboles encontrados: " << arbolesConCaja->size() << endl;
            for (set<Arbol*>::iterator it = (*arbolesConCaja).begin(); it != (*arbolesConCaja).end();it++) {
                cout << "\t" << (*it)->getAssetNum() << " - " << (*it)->getNombreComun()
                        << " - " << (*it)->getNombreDistrito() << endl;
            }


            cout << "\nAPARTADO 2: CAJAS NIDO ASOCIADAS A UN ÁRBOL\n";
            unsigned int cajasEnArbol = control.contarCajasEnArbol();
            cout << "\tCajas nido asociadas a un árbol: " << cajasEnArbol << endl;
            cout << "\tCajas nido sin asociar: " << control.getTamNidos() - cajasEnArbol << endl;

            cout << "\nAPARTADO 3: CAJAS NIDO EN EL DISTRITO CENTRO\n";
            vector<CajaNido *> *cajasDistrito = control.cajasEnDistrito(DISTRITO);
            cout << "\tCajas nido encontradas: " << cajasDistrito->size() << endl;
           for(int i =0; i < cajasDistrito->size(); i++){
                cout << "\tCaja " << i << ": ";
                if ((*cajasDistrito)[i]->estaEnArbol()) {
                    cout << "asociada al árbol " << (*cajasDistrito)[i]->getArbol()->getAssetNum() << endl;
                } else {
                    cout << "sin asociar" << endl;
                }
            }

            cout << "\nAPARTADO 4: DETALLE DE CINCO CAJAS NIDO\n";
            const unsigned int CAJAS_APARTADO_5[] = {69, 74, 79, 84, 89};
            for (int i=0; i < 5; i++) {
                CajaNido *caja = control.getNido(CAJAS_APARTADO_5[i]);
                if (caja == nullptr) {
                    cout << "\tCaja de la línea " << CAJAS_APARTADO_5[i]+1 << " no encontrada" << endl << endl;
                    continue;
                }
                cout << "\t" << "caja de la línea " << CAJAS_APARTADO_5[i]+1 << endl;
                cout << "\t" << "coordenadas de la caja: ";
                mostrarCoordenadas(caja->getCoordenadas());
                cout << endl;
                if (caja->estaEnArbol()) {
                    Arbol *arbol = caja->getArbol();
                    double distancia2 = caja->getCoordenadas().distancia2(arbol->getCoordenadas());
                    cout << "\t" << "identificador del árbol: " << arbol->getAssetNum() << endl;
                    cout << "\t" << "coordenadas del árbol: ";
                    mostrarCoordenadas(arbol->getCoordenadas());
                    cout << endl;
                    cout << "\t" << "distancia: " << fixed << setprecision(2) << sqrt(distancia2) << " m"
                            << " (al cuadrado " << distancia2 << ")" << defaultfloat << setprecision(6) << endl;
                    cout << "\t" << (distancia2 < 100 ? "cumple" : "NO cumple")
                            << " la condición de estar a menos de 10 metros" << endl;
                } else {
                    cout << "\t" << "sin árbol asociado: no hay ninguno a menos de 10 metros" << endl;
                }
                cout << endl;
            }

            cout << "APARTADO 5: PARQUES CON ALGUNA CAJA NIDO\n";
            set<Parque *> *parquesConCaja = control.parquesConCajaNido();
            cout << "\tParques encontrados: " << parquesConCaja->size() << endl;
            for (set<Parque*>::iterator it = (*parquesConCaja).begin(); it != (*parquesConCaja).end() ; it++) {
                cout << "\t" << (*it)->getCodigoParque() << " - " << (*it)->getNombreParque() << endl;
            }
        }

        //Ejercicio práctica 6
        {
            std::cout << "EJERCICIOS PRÁCTICA 6" << std::endl;
            std::cout << "APARTADO 1: ÁRBOLES EN UN RADIO DE 50 METROS" << std::endl;
            Arbol *arbolCentro = control.buscarArbol("6925456");
            std::vector<Arbol *> *arbolesRadio = control.buscarArbolesRadio( 50, *arbolCentro);
            std::cout << "\t Árboles en el radio: " << to_string(arbolesRadio->size()) << std::endl;
            for (int i = 0; i < 10 && i < arbolesRadio->size(); ++i) {
                cout << "\t" << (*arbolesRadio)[i]->getAssetNum() << " - " << (*arbolesRadio)[i]->getNombreComun()
                        << " - " << (*arbolesRadio)[i]->getNombreDistrito() << endl;
            }


            std::cout << "\nAPARTADO 2: BUSCAR POR ID" << std::endl;
            std::vector<std::string> ids = {"5231690", "5231639", "5231684", "10056244"};
            std::vector<Arbol> buscados; //Copia porque algunos se borran después
            for (std::string id: ids) {
                Arbol *arbol = control.buscarArbol(id);
                buscados.emplace_back(*arbol);
                cout << "\t" << arbol->getAssetNum() << " - " << arbol->getNombreComun()
                        << " - " << arbol->getNombreDistrito() << endl;
                cout << "\t\tParque: " << arbol->getParque()->getNombreParque() << endl;
                cout << "\t\tEspecie: " << arbol->getNombreComun() << endl;
            }

            std::cout << "\nAPARTADO 3: BORRAR ÁRBOLES QUEMADOS DE PARQUE LABORATORIO DE CULTIVO IN VITRO" << std::endl;
            string nombreParque = "LABORATORIO DE CULTIVO IN VITRO";
            int totaArboles_antes = control.get_tree_name().size();
            Parque pq_antes = *control.buscarParque(nombreParque);
            Arbol *arbol;
            int size = totaArboles_antes;
            for (int i =0;  i < pq_antes.get_contenedor().size(); i++) {
                arbol = pq_antes.get_contenedor()[i];
                if(arbol) {
                    control.borrarArbol(arbol->getAssetNum());
                    size--;
                }
            }
            Parque *pq_despues = control.buscarParque(nombreParque);
            std::cout << "\tParque antes: " << pq_antes.get_contenedor().size() << std::endl;
            std::cout << "\tParque despues: " << pq_despues->get_contenedor().size() << std::endl;
            std::cout << "\tControl antes: " << totaArboles_antes << std::endl;
            std::cout << "\tControl despues: " << size << std::endl;


            std::cout << "\nAPARTADO 4: VOLVER A BUSCAR ÁRBOLES" << std::endl;
            for (std::string id: ids) {
                Arbol *arbol = control.buscarArbol(id);
                if (arbol) {
                    std::cout << "\t" << id << " está" << std::endl;
                } else {
                    std::cout << "\t" << id << " no está" << std::endl;
                }
            }

            std::cout << "\nAPARTADO 5: REEMPLAZAR ÁRBOLES BORRADOS" << std::endl;
            //Solo insertará los que no estén
            for (Arbol arbol: buscados) {
                arbol.set_nombre_distrito("Repoblado");
                control.insertaArbol(arbol);
            }

            //Volver a buscarlos depués de insertarlos
            for (Arbol busc: buscados) {
                Arbol *arbol = control.buscarArbol(busc.getAssetNum());
                if (arbol != nullptr) {
                    //Los repoblados tienen cambiado el nobmre del distrito
                    cout << "\t" << arbol->getAssetNum() << " - " << arbol->getNombreComun()
                            << " - " << arbol->getNombreDistrito() << endl;
                    cout << "\t\tParque: " << arbol->getParque()->getNombreParque() << endl;
                    cout << "\t\tEspecie: " << arbol->getNombreComun() << endl;
                } else {
                    std::cout << "\t" << busc.getAssetNum() << " no está" << std::endl;
                }
            }
        }

        //Ejercicio de parejas
        {
            cout << "\nEJERCICIO DE PAREJAS" << endl;
            const string RETIRO = "JARDINES DEL BUEN RETIRO";

            cout << "APARTADO 1: CRECIMIENTO DE LOS ÁRBOLES DEL RETIRO" << endl;
            const string CASTANO = "Castaño de indias";
            vector<Arbol*> *castanos = control.crecimientoEspecie(RETIRO, CASTANO, 3, 5);
            mostrarCrecimiento(control, CASTANO, castanos);

            const string PLATANO = "Plátano de sombra/Platanus x hybrida";
            vector<Arbol*> *platanos = control.crecimientoEspecie(RETIRO, PLATANO, 8, 7);
            mostrarCrecimiento(control, PLATANO, platanos);

            cout << "\nAPARTADO 2: ÁRBOLES ALREDEDOR DEL MÁS ALTO DEL RETIRO" << endl;
            const float RADIO_MAS_ALTO = 50;
            Arbol *masAlto = control.arbolMasAltoParque(RETIRO);
            if (masAlto == nullptr) {
                cout << "\tNo se ha encontrado el árbol más alto de " << RETIRO << endl;
            } else {
                vector<Arbol *> alrededor = control.arbolesAlrededor(masAlto, RADIO_MAS_ALTO);
                cout << "\tÁrbol más alto: " << masAlto->getAssetNum() << " - " << masAlto->getNombreComun()
                        << " - " << masAlto->getAltura() << " m" << endl;
                cout << "\tÁrboles a menos de " << RADIO_MAS_ALTO << " m: " << alrededor.size() << endl;
                cout << "\tEspecies distintas entre ellos: " << control.contarEspeciesArboles(alrededor) << endl;
            }

           /* std::cout << "\nAPARTADO VOLUNTARIO: DIBUJAR LA MALLA EN UNA IMAGEN" << std::endl;
            control.dibujarMalla();*/
        }
    } catch (const exception &error) {
        cerr << "\nError: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
