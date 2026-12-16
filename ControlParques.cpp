//
// Created by almar on 05/10/2026.
//

#include "ControlParques.h"
#include <algorithm>
#include <cmath>
#include <ranges>
#include <set>
#include "img/img.h"
#include "LectorCSV.h"

/**
 * @brief Constructor parametrizado de ControlParques. Carga especies, parques, árboles y cajas nido desde ficheros CSV, inicializa la malla regular y asocia los nidos.
 * @param nomFichEspecies Ruta del fichero CSV con los datos de las especies.
 * @param nomFichParques Ruta del fichero CSV con los datos de los parques.
 * @param nomFicheroArboles Ruta del fichero CSV con los datos de los árboles.
 * @param nomFicheroNido Ruta del fichero CSV con los datos de las cajas nido.
 * @param factorCarga Factor de carga inicial para la tabla hash de árboles.
 * @throws std::invalid_argument Si los nombres de ficheros de especies o parques están vacíos.
 * @throws std::runtime_error Si ocurre algún error al abrir o leer cualquiera de los ficheros CSV.
 */
ControlParques::ControlParques(const string &nomFichEspecies, const string &nomFichParques, const string &nomFicheroArboles, const string &nomFicheroNido
	, float factorCarga ) {


	if(nomFichEspecies.empty() || nomFichParques.empty()) {
		throw invalid_argument("[ControlParques]: parametros no validos ");
	}
	if(!LectorCSV::cargarEspecies(this->variantes, nomFichEspecies)) {
		throw std::runtime_error("[ControlParques:cargaEspecies]: error al abrir fichero ");
	}
	cout << "cargadas las especies " << endl;

	LectorCSV a;

	if(!LectorCSV::cargarParques(this->parques, nomFichParques)) {
		throw std::runtime_error("[ControlParques:cargaParques]: error al abrir fichero ");
	}
	this->arboles = ThashArbol(800000, factorCarga); //ESTABLECEMOS EL FACTOR CARTA Y LA CANT DE ELEMENTOS

	cout << "cargados los parques" << endl;
	if(!a.cargosArbol(this->arboles, nomFicheroArboles, this->parques, this->variantes,treeName)) { // lectura de arboles y ligue entre arbol y parque
		throw std::runtime_error("[ControlParques:cargaArboles]: error al abrir fichero ");
	}
	cout << "Cargados los arboles" << endl;

	//creación de malla
	//buscamos los puntos mayores y menores en tree name


	multimap<string, Arbol*>::iterator it = this->treeName.begin();
	float x_min = it->second->getCoordenadas().getx();
	float x_max = x_min;

	float y_min = it->second->getCoordenadas().gety();
	float y_max = y_min;
	it++;

	for(; it != this->treeName.end(); it++) {
		if(it->second->getCoordenadas().getx() < x_min) {
			x_min = it->second->getCoordenadas().getx();
		}
		if(it->second->getCoordenadas().getx() > x_max) {
			x_max = it->second->getCoordenadas().getx();
		}
		if(it->second->getCoordenadas().gety()  <y_min) {
			y_min = it->second->getCoordenadas().gety();
		}
		if(it->second->getCoordenadas().gety() > y_max) {
			y_max = it->second->getCoordenadas().gety();
		}
	}

	this->grid = MallaRegular<Arbol*>(x_min, y_min, x_max, y_max, 315);

	insertarArbolesMalla();

	if(!LectorCSV::cargarNido(nomFicheroNido, this->nidos, this)) {
		throw std::runtime_error("[ControlParques:cargaNido]: error al abrir fichero ");
	}
	cout << "Cargados los nidos" << endl;

	//las asignacion entre aja nido y arbples se hace usando el grid
	this->asginarNidosArboles();
	cout << "Asignados los nidos a los arboles " << endl;

}

/**
 * @brief Destructor de la clase ControlParques. Libera las estructuras auxiliares.
 */
ControlParques::~ControlParques() {
	this->treeName.clear();
}

/**
 * @brief Busca un parque por su nombre exacto.
 * @param nombre Nombre del parque a buscar.
 * @return Parque* Puntero al objeto Parque si se encuentra, o nullptr en caso contrario.
 */
Parque * ControlParques::buscarParque(const string &nombre) {
	for(map<int,Parque>::iterator i = this->parques.begin(); i != this->parques.end(); i++) {
		if(i->second.getNombreParque() == nombre) {
			return &i->second;
		}
	}
	return nullptr;
}

/**
 * @brief Obtiene un listado de especies cuyo nombre científico contiene la subcadena indicada.
 * @param cadena Subcadena a buscar dentro del nombre científico.
 * @return vector<Especie>& Referencia a un vector dinámico con las especies que coinciden.
 */
vector<Especie> & ControlParques::listadoEspecieSubNombre(const string &cadena) {

	vector<Especie> *listad = new vector<Especie>();
	for(map<string,Especie>::iterator i = this->variantes.begin(); i != this->variantes.end(); i++) {
		if(i->second.get_nombre_cientifico().find(cadena)){
			listad->push_back(i->second);
		}
	}
	return *listad;
}

/**
 * @brief Devuelve el mapa de especies/variantes cargadas en el sistema.
 * @return map<string, Especie>& Referencia al mapa de especies indexado por nombre.
 */
map<string, Especie> & ControlParques::getVariantes() {
	return this->variantes;
}

/**
 * @brief Devuelve el mapa de parques cargados en el sistema.
 * @return map<int, Parque>& Referencia al mapa de parques indexado por su identificador numérico.
 */
map<int,Parque> & ControlParques::getparques() {
	return this->parques;
}

/**
 * @brief Devuelve la tabla hash que almacena todos los árboles.
 * @return ThashArbol& Referencia a la estructura ThashArbol de árboles.
 */
ThashArbol & ControlParques::getArboles() {
	return this->arboles;
}

/**
 * @brief Busca un árbol en la tabla hash a partir de su número de activo (AssetNum).
 * @param asnum Cadena con el identificador único del árbol.
 * @return Arbol* Puntero al Arbol encontrado, o nullptr si no existe.
 */
Arbol *ControlParques::buscarArbol(const string &asnum) {
	Arbol *a = this->arboles.buscar(djb2(asnum.c_str()));

	return a;
}

/**
 * @brief Elimina un parque del sistema dado su nombre.
 * @param nombre Nombre exacto del parque a eliminar.
 */
void ControlParques::eliminarParque(const string &nombre) {
	bool terminar = false;

	for(map<int,Parque>::iterator i= this->parques.begin(); i!=this->parques.end() &&!terminar; i++) {
		if(i->second.getNombreParque() == nombre) {
			this->parques.erase(i);
			terminar=true;
		}
	}
}

/**
 * @brief Ordena y devuelve los árboles pertenecientes a un parque concreto.
 * @param nombre_parque Nombre del parque del cual obtener los árboles.
 * @return vector<Arbol*>* Puntero al vector de punteros a Arbol del parque, o nullptr si el parque no existe.
 */
vector<Arbol*> * ControlParques::listaArbolesParque(const string &nombre_parque) {

	for(map<int,Parque>::iterator i = this->parques.begin(); i != this->parques.end(); i++) {
		if(i->second.getNombreParque() == nombre_parque) {
			i->second.ordenaArboles();

			return &i->second.get_contenedor();
		}
	}
	return nullptr;
}

/**
 * @brief Busca todos los árboles cuyos identificadores numéricos estén dentro de un rango [asNumMin, asNumMax].
 * @param asNumMin Límite inferior del rango de búsqueda (en formato cadena).
 * @param asNumMax Límite superior del rango de búsqueda (en formato cadena).
 * @return vector<Arbol*>& Referencia a un vector dinámico con los punteros a los árboles encontrados.
 * @throws std::invalid_argument Si la cota inferior es mayor que la superior.
 */
vector<Arbol *> & ControlParques::buscarArbolesRango(const string &asNumMin, const string &asNumMax) {
	vector<Arbol*> *nuevo = new vector<Arbol *>;

	if(asNumMin > asNumMax) {
		throw invalid_argument("[BUSCAR_ARBOLES_RANGO] se a introducido una cota inferior con valor mayor que la cota superior");
	}

	int min = stoi(asNumMin);
	int max = stoi (asNumMax);
	Arbol *aux;
	for(int i=min; i <= max; i++) {
		aux = this->buscarArbol(std::to_string(i));
		if(aux) nuevo->push_back(aux);
	}

	return *nuevo;
}
/**
 * @brief Busca el árbol de mayor altura entre todos los parques registrados.
 * @return Arbol* Puntero al Arbol más alto encontrado, o nullptr si no hay árboles.
 */
Arbol *ControlParques::getArbolMasAlto() {

	Arbol *encontrado = nullptr;
	Arbol *aux; 

	for(map<int,Parque>::iterator i = this->parques.begin(); i != this->parques.end(); i++) {

		aux = i->second.arbolMasAlto();
		if((aux ) && (!encontrado || aux->get_altura() > encontrado->get_altura())) {
			encontrado = aux;
		}
	}
	return encontrado; 
}
/**
 * @brief Devuelve el número total de árboles indexados en el multimapa treeName.
 * @return int Cantidad de elementos en treeName.
 */
int ControlParques::getTamTreeName() {
	return this->treeName.size();
}

/**
 * @brief Comprueba si un tipo de planta ya se encuentra dentro de un vector dado.
 * @param tipo_planta Tipo de planta a comprobar.
 * @param tipos Vector de tipos de planta donde realizar la búsqueda.
 * @return true Si el tipo ya está en el vector.
 * @return false Si el tipo no se encuentra en el vector.
 */
bool ControlParques::buscar_tipo_planta(const TipoPlanta &tipo_planta,  vector<TipoPlanta> tipos) {
	for(int i =0; i < tipos.size(); i++) {
		if(tipos[i] == tipo_planta) {
			return true;
		}
	}
	return false;
}

/**
 * @brief Cuenta cuántas especies distintas hay en un parque determinado.
 * @param nombreparque Nombre del parque a consultar.
 * @return unsigned int Número de especies distintas en el parque (0 si el parque no existe).
 */
unsigned int ControlParques::contarEspecies(const string &nombreparque) {
	Parque *p = buscarParque(nombreparque);
	if(p) return p->contarEspecies();
	return 0;
}

/**
 * @brief Cuenta el número total de tipos de planta distintos (excluyendo NONE) presentes en todos los parques.
 * @return unsigned int Cantidad de tipos de planta diferentes encontrados.
 */
unsigned int ControlParques::contarTipos() {

	vector<TipoPlanta> encontradas;
	TipoPlanta aux;
	for (map<int, Parque>::iterator i = this->parques.begin(); i != this->parques.end(); i++ ){
		for(int j=0; j < i->second.get_contenedor().size(); j++ ) {
			aux = Especie::stringtotp(  i->second.get_contenedor()[j]->getTipoEspecie());
			if( !buscar_tipo_planta(aux, encontradas) && aux != TipoPlanta::NONE) {
				encontradas.push_back(aux);
			}
		}
	}
	return encontradas.size();
}

/**
 * @brief Obtiene una lista con los parques que contienen al menos un árbol del nombre común indicado.
 * @param nombre_comun Nombre común del árbol a buscar.
 * @return list<Parque>* Puntero a una lista dinámica de objetos Parque, o nullptr si no se encuentra ninguno.
 */
list<Parque>* ControlParques::listarParqueArbol(string nombre_comun) {

	list<Parque> * encontrados = new list<Parque>();
	bool hay = false;

	//recorremos los parques
	for(map<int, Parque>::iterator i = this->parques.begin(); i!= this->parques.end(); i++) {
		hay = false;
		//recorremos los arboles dentro de los parques
		for(vector<Arbol*>::iterator j = i->second.get_contenedor().begin(); j != i->second.get_contenedor().end() && !hay; j++ ) {
			if(j.operator*()->getNombreComun() == nombre_comun ) {
				hay = true;
			}
		}
		if(hay) encontrados->push_back(i->second);
	}
	if(!encontrados->empty()) return  encontrados;

	return nullptr;
}

/**
 * @brief Busca todos los árboles cuyo nombre común coincida exactamente con el especificado.
 * @param nombre_comun Nombre común exacto a buscar.
 * @return vector<Arbol*>* Puntero a un vector dinámico con copias de los árboles encontrados, o nullptr si no hay coincidencias.
 */
vector<Arbol *>* ControlParques::buscarArbolNombreComun(string nombre_comun) {
	vector<Arbol*> *encontrados = new vector<Arbol *>();

	for(multimap<string,Arbol*>::iterator i = this->treeName.begin(); i != this->treeName.end(); i++) {
		if(i->second->getNombreComun() == nombre_comun) {
			encontrados->push_back(new Arbol(*i->second));
		}
	}
	if(!encontrados->empty()) return encontrados;

	return nullptr;
}
/**
 * @brief Busca árboles cuya primera palabra del nombre común coincida con la cadena dada.
 * @param ncomun Primera palabra del nombre común a buscar.
 * @return vector<Arbol*>* Puntero a un vector dinámico con copias de los árboles encontrados, o nullptr si no hay coincidencias.
 */
vector<Arbol*> *ControlParques::buscarArbolNombreComunComienzo(string ncomun) {

	vector<Arbol*> *encontrados = new vector<Arbol *>();

	string aux;
	for(multimap<string,Arbol*>::iterator i = this->treeName.begin(); i != this->treeName.end(); i++) {

		size_t pos = i->second->getNombreComun().find(" ");
		aux = i->second->getNombreComun().substr(0, pos);
		if(aux == ncomun) {
			encontrados->push_back(new Arbol(*i->second));
		}
	}
	if(encontrados->size() >0) return encontrados;

	return nullptr;
}

/**
 * @brief Cuenta el número total de árboles ubicados en un barrio específico.
 * @param num_barrio Número identificador del barrio.
 * @return int Cantidad de árboles en dicho barrio.
 */
int ControlParques::contarArbolesBarrio(int num_barrio) {

	int contador=0;

	//recorremos todos los arboles
	for(multimap<string,Arbol*>::iterator i = this->treeName.begin(); i != this->treeName.end(); i++) {
		if(i->second->get_num_barrio() == num_barrio) {
			contador++;
		}
	}

	return contador;
}
/**
 * @brief Determina cuál es la especie más frecuente dentro de un parque concreto.
 * @param nombreParque Nombre del parque a analizar.
 * @return Especie* Puntero a la Especie más común en ese parque, o nullptr si el parque no existe.
 */
Especie * ControlParques::especieMasComunEnParque(const string &nombreParque) {

	for(map<int, Parque>::iterator i = this->parques.begin(); i != this->parques.end(); i++) {
		if(i->second.getNombreParque() == nombreParque) {
			return i->second.especieMasComun();
		}
	}
	return nullptr;
}
/**
 * @brief Calcula el código hash de una cadena de caracteres utilizando el algoritmo djb2.
 * @param str Cadena de caracteres terminada en nulo a dispersar.
 * @return unsigned long Valor hash generado.
 */
unsigned long ControlParques::djb2(const char *str) {
	unsigned long hash = 5381;
	int c;
	while (c = *str++) hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
	return hash;
}

/**
 * @brief Devuelve la cantidad total de cajas nido cargadas en el sistema.
 * @return unsigned int Número de cajas nido almacenadas.
 */
unsigned int ControlParques::getTamNidos() const {
	return nidos.size();
}

/**
 * @brief Busca árboles que pertenezcan a un nombre común y a un número de distrito concretos.
 * @param nombreComun Nombre común del árbol.
 * @param numDistrito Número identificador del distrito.
 * @return list<Arbol*>& Referencia a una lista de punteros a Arbol que cumplen ambas condiciones.
 */
list<Arbol *> &ControlParques::buscarArbolesPorEspecieYDistrito(const string &nombreComun, int numDistrito) {
	list<Arbol *> lista ;

	for(multimap<string,Arbol*>::iterator i = this->treeName.begin(); i != this->treeName.end(); i++) {
		if(i->second->getNombreComun() == nombreComun && i->second->getNumDistrito() == numDistrito) {
			lista.push_back(i->second);
		}
	}
	return lista;
}

/**
 * @brief Devuelve todos los árboles del distrito indicado que tengan al menos una caja nido asociada.
 * @param ndistrito Nombre del distrito a consultar.
 * @return set<Arbol*>* Conjunto dinámico de punteros a los árboles con caja nido en ese distrito.
 */
set<Arbol *> *ControlParques::arbolesCajaDistrito(const string &ndistrito) {
	set<Arbol*> *arbolesConCaja = new set<Arbol *>();
	for (int i = 0; i < nidos.size(); i++) {
		Arbol * a = this->nidos[i].getArbol();
		if (a && a->getNombreDistrito() == ndistrito) {
			arbolesConCaja->insert(a);
		}
	}

	return arbolesConCaja;
}

/**
 * @brief Cuenta cuántas cajas nido están actualmente asociadas a algún árbol.
 * @return unsigned int Cantidad de cajas nido instaladas en árboles.
 */
unsigned int ControlParques::contarCajasEnArbol() {
	unsigned int contador = 0;

	for (int i = 0; i < nidos.size(); i++) {
		if (nidos[i].estaEnArbol() == true) {
			contador++;
		}
	}

	return contador;
}

/**
 * @brief Devuelve todas las cajas nido ubicadas en el distrito indicado.
 * @param nbre_distrito Nombre del distrito a consultar.
 * @return vector<CajaNido*>* Vector dinámico de punteros a las cajas nido ubicadas en dicho distrito.
 */
vector<CajaNido *> *ControlParques::cajasEnDistrito(const string &nbre_distrito) {
	vector<CajaNido*> *vectorNidos = new vector<CajaNido *>();

	for (int i = 0; i < nidos.size(); i++) {
		if (nidos[i].getDistrito() == nbre_distrito) {
			vectorNidos->push_back(&nidos[i]);
		}
	}

	return vectorNidos;
}
/**
 * @brief Muestra por salida estándar las estadísticas de rendimiento y colisiones de la tabla hash de árboles.
 */
void ControlParques::mostrarEstadoTabla() {
	cout << "------------ESTADO DE LA TABLA HASH------------"<<endl;
	cout << "Colisiones en la insercion mas costosa: " << arboles.max_Colisiones() << endl;
	cout << "Veces que se superan las 10 colisiones: " << arboles.numMax10() << endl;
	cout << "Promedio de colisiones por insercion: " << arboles.promedioColisiones() << endl;
	cout << "Factor de carga de la tabla: " << arboles.factorCarga() << endl;
	cout << "Tamanio de la tabla: " << arboles.tamTabla() << endl;
}
/**
 * @brief Inserta todos los árboles almacenados en treeName dentro de la malla espacial (grid).
 */
void ControlParques::insertarArbolesMalla() {

	multimap<string, Arbol*>::iterator it = this->treeName.begin();
	while(it != this->treeName.end() ){
		this->grid.insertar(it->second->getCoordenadas().getx(),it->second->getCoordenadas().gety(), it->second );
		it++;
	}
}

/**
 * @brief Devuelve el tamaño físico actual de la tabla hash de árboles.
 * @return unsigned int Capacidad total de la tabla hash.
 */
unsigned int ControlParques::getTamTabla() {
	return arboles.tamTabla();
}
/**
 * @brief Inserta un nuevo árbol en todas las estructuras de datos del sistema (multimapa, malla regular y tabla hash).
 * @param ar Objeto Arbol constante a insertar.
 */
void ControlParques::insertaArbol(const Arbol &ar) {

	Arbol *a = new Arbol(ar);

	this->treeName.insert({ar.getAssetNum(),a});
	this->grid.insertar(a->getCoordenadas().getx(), a->getCoordenadas().gety(), a);
	this->arboles.insertar(djb2(a->getAssetNum().c_str()),*a);
}
/**
 * @brief Asigna cada caja nido a su árbol más cercano si la distancia entre ambos es menor o igual a 100 unidades.
 */
void ControlParques::asginarNidosArboles() {

	Arbol *arbol_mascercano= nullptr;
	for(int i =0; i < this->nidos.size(); i++) {
		arbol_mascercano = this->buscarArbolCercano(this->nidos[i], 10);

		nidos[i].setArbol(arbol_mascercano);
	}
}

/**
 * @brief Obtiene un puntero a la caja nido situada en la posición indicada del vector.
 * @param i Índice de la caja nido en el contenedor.
 * @return CajaNido* Puntero al objeto CajaNido correspondiente.
 */
CajaNido * ControlParques::getNido(int i) {
	return &this->nidos[i];
}

/**
 * @brief Obtiene el conjunto de parques que tienen al menos un árbol con una caja nido asignada.
 * @return set<Parque*>* Puntero a un std::set dinámico con los punteros a los parques correspondientes.
 */
set<Parque *> *ControlParques::parquesConCajaNido() {
	set<Parque*> *aux = new set<Parque *>();
	Parque *parque;

	for(int i =0;i < this->nidos.size(); i++) {
		if(nidos[i].getArbol()) {
			parque = this->nidos[i].getArbol()->getParque();
			if(parque && !aux->contains(parque)) {
				aux->insert(parque);
			}
		}
	}
	return aux;
}

/**
 * @brief Devuelve una referencia a la malla regular espacial de árboles.
 * @return MallaRegular<Arbol*>& Referencia a la estructura MallaRegular.
 */
MallaRegular<Arbol *>& ControlParques::getGrid() {
	return this->grid;
}

/**
 * @brief Redimensiona y redispersa la tabla hash de árboles al nuevo tamaño indicado.
 * @param tam Nuevo tamaño físico deseado para la tabla hash.
 */
void ControlParques::redispersar(unsigned int tam) {
	this->arboles.redispersar(tam);
}

/**
 * @brief Devuelve una copia del multimapa que indexa los árboles por nombre.
 * @return std::multimap<string, Arbol*> Copia del contenedor treeName.
 */
std::multimap<string, Arbol *> ControlParques::get_tree_name() const {
	return treeName;
}

/**
 * @brief Elimina un árbol de todas las estructuras del sistema (multimapa, tabla hash, malla espacial y parque asociado).
 * @param assNum Identificador único (AssetNum) del árbol a eliminar.
 */
void ControlParques::borrarArbol(const string &assNum) {

	Arbol *a = this->arboles.buscar(djb2(assNum.c_str()));
	//eliminamos del multimapa
	multimap<string, Arbol*>::iterator it = this->treeName.find(a->getNombreComun());

	if( it != this->treeName.end()) {
		 this->treeName.erase(it);
		//cout << "Arbol " << assNum << " eliminado del multimapa " << endl;

	}

	//eliminamos de tabla hash
	if(this->arboles.borrar(djb2(assNum.c_str())) ) {
		//cout << "Arbol " << assNum << " eliminado de la tabla hash " << endl;
	}

	if (this->grid.borrar(a->getCoordenadas().getx(), a->getCoordenadas().gety(), a)) {
		//cout << "Arbol "  << assNum << " eliminado de la malla " << endl;
	}

	Parque *p = a->getParque();
	p->borrarArbol(*a);
	a=nullptr;

}

/**
 * @brief Busca el árbol más cercano a una caja nido dentro de un radio máximo determinado.
 * @param caja Referencia a la CajaNido desde la cual se mide la distancia.
 * @param distancia Radio máximo de búsqueda.
 * @return Arbol* Puntero al árbol más cercano dentro del radio, o nullptr si no existe ninguno.
 */
Arbol * ControlParques::buscarArbolCercano(CajaNido &caja, const float &distancia) {

	//vector con los arboles que se encuentra a 10mts
	vector<Arbol*> *encontrados = this->grid.buscaRadio(caja.getCoordenadas().getx(), caja.getCoordenadas().gety(), distancia);
	Arbol *arbol = nullptr;
	if(!encontrados->empty()){
		 arbol = (*encontrados)[0]; //arbol que se encuentre a menor distancia
		float d_minima = (*encontrados)[0]->getCoordenadas().distancia2(caja.getCoordenadas());
		float d=0;
		for(int i =1; i < encontrados->size(); i++ ) {
			d = (*encontrados)[i]->getCoordenadas().distancia2(caja.getCoordenadas());
			if( d < d_minima ) {
				d_minima = d;
				arbol = (*encontrados)[i];
			}
		}
	}

	return arbol;
}

/**
 * @brief Devuelve todos los árboles cercanos a un árbol de referencia dentro de un radio dado.
 * @param radio Distancia máxima de búsqueda alrededor del árbol.
 * @param arbol Árbol que actúa como centro de la búsqueda.
 * @return vector<Arbol*>* Vector dinámico con los punteros a los árboles encontrados en el radio.
 */
vector<Arbol *> *ControlParques::buscarArbolesRadio(const float &radio, const Arbol &arbol) {

	vector<Arbol*> *encontrados = nullptr;

	encontrados = this->grid.buscaRadio(arbol.getCoordenadas().getx(), arbol.getCoordenadas().gety(), radio);

	return encontrados;
	
	
}
/**
 * @brief Ajusta proporcionalmente la altura y el perímetro de los árboles de una especie concreta dentro de un parque.
 * @param nombreParque Nombre del parque donde se encuentran los árboles.
 * @param nombreComun Nombre común de la especie a modificar.
 * @param altura Factor divisor para actualizar la altura de los árboles.
 * @param envergadura Factor divisor para actualizar el perímetro de los árboles.
 * @return vector<Arbol*>* Vector dinámico con los punteros a los árboles modificados.
 */
vector<Arbol *> *ControlParques::crecimientoEspecie(const string &nombreParque, const string &nombreComun,
													float altura, float envergadura) {
	vector<Arbol*> *antes = new vector<Arbol*>();
	Parque *parque = buscarParque(nombreParque);

	if (parque) {
		for (int i = 0; i < parque->get_contenedor().size(); i++) {
			Arbol *arbol = parque->get_contenedor()[i];
			if (arbol->getEspecie()->get_nombre_comun() == nombreComun) {
				antes->push_back(new Arbol(*arbol)); //copia antes del cambio

				arbol->setAltura(arbol->getAltura() * (1 + altura / 100));
				arbol->setPerimetro(arbol->getPerimetro() * (1 + envergadura / 100));

				//actualizamos tambien el de la tabla hash
				Arbol *enTabla = buscarArbol(arbol->getAssetNum());
				if (enTabla) {
					enTabla->setAltura(arbol->getAltura());
					enTabla->setPerimetro(arbol->getPerimetro());
				}
			}
		}
	}
	return antes;
}

/**
 * @brief Obtiene el árbol de mayor altura dentro de un parque específico.
 * @param nombreParque Nombre del parque a consultar.
 * @return Arbol* Puntero al árbol más alto del parque.
 */
Arbol* ControlParques::arbolMasAltoParque(const string &nombreParque) {
	Parque *parque = buscarParque(nombreParque);
	if (!parque) {
		return nullptr;
	}
	Arbol *arbol = parque->arbolMasAlto();
	return arbol;
}

/**
 * @brief Obtiene todos los árboles situados alrededor de un árbol central dentro de un radio dado.
 * @param centro Puntero al árbol que actúa como centro de búsqueda.
 * @param radio Radio de búsqueda alrededor del árbol central.
 * @return vector<Arbol*> Vector con los punteros a los árboles encontrados en el entorno.
 */
vector<Arbol*> ControlParques::arbolesAlrededor(Arbol *centro, float radio) {
	vector<Arbol*> estan;

	if (centro) {
		vector<Arbol*> *alrededor = buscarArbolesRadio(radio,*centro);
		for (int i=0; i<alrededor->size(); i++) {
			estan.push_back((*alrededor)[i]);
		}
	}

	return estan;
}

/**
 * @brief Cuenta cuántas especies distintas hay dentro de un vector dado de árboles.
 * @param arboles Vector constante de punteros a Arbol a analizar.
 * @return unsigned int Número de códigos de especie únicos encontrados.
 */
unsigned int ControlParques::contarEspeciesArboles(const vector<Arbol *> &arboles) {
	set<string> especies;
	if (!arboles.empty()) {
		for (int i = 0; i < arboles.size(); i++) {
		//	if (!especies.contains(arboles[i]->getCodigoEspecie())) { //la especie no esta en el conjunto
				especies.insert(arboles[i]->getCodigoEspecie());
		//	}
		}
	}
	return   especies.size(); //dado que el conjunto solo tiene especies distintas sacamos el tam

}
/**
 * @brief Dibuja una malla o mapa representativo del parque y lo guarda como una imagen PPM.
 *
 * Este método genera una imagen de 600x600 píxeles con fondo blanco, mapeando las
 * coordenadas UTM reales del sistema a coordenadas de píxeles en la pantalla.
 *
 * Durante el proceso:
 * - Los árboles almacenados en `treeName` se dibujan como píxeles de color verde.
 * - Las cajas nido almacenadas en `nidos` se dibujan como grupos de píxeles más grandes
 *   y de color rojo (siempre que se encuentren dentro de los límites de la imagen).
 *
 * Una vez procesados todos los elementos, la imagen resultante se almacena en el disco
 * con el nombre por defecto "mapa.ppm".
 *
 * @note Este método hace uso de los límites obtenidos de `grid` para realizar la escala
 *       adecuada entre metros y píxeles.
 */
void ControlParques::dibujarMalla() {
	const int TAM = 600;
	RGBColor blanco(255, 255, 255);
	Img img(TAM, TAM, blanco);

	float xMin = grid.get_x_min();
	float yMin = grid.get_y_min();
	float pixelPorMetroX = (TAM - 1) / (grid.get_x_max() - xMin);
	float pixelPorMetroY = (TAM - 1) / (grid.get_y_max() - yMin);

	//arboles en verde
	for (multimap<string, Arbol*>::iterator it = treeName.begin(); it != treeName.end(); it++) {
		UTM c = it->second->getCoordenadas();
		int x = (c.getx() - xMin) * pixelPorMetroX;
		int y = TAM - 1 - (c.gety() - yMin) * pixelPorMetroY; //la Y va invertida
		img.pintarPixel(x, y, 0, 100, 0);
	}

	//cajas nido en rojo, mas grandes y encima de los arboles
	for (int i = 0; i < nidos.size(); i++) {
		UTM c = nidos[i].getCoordenadas();
		int x = (c.getx() - xMin) * pixelPorMetroX;
		int y = TAM - 1 - (c.gety() - yMin) * pixelPorMetroY;
		//alguna caja puede caer fuera de la zona de los arboles
		if (x >= 0 && x < TAM - 3 && y >= 0 && y < TAM - 3) {
			img.pintarPixelGrande(x, y, 165, 75, 0);
			img.pintarPixelGrande(x + 2, y, 165, 75, 0);
			img.pintarPixelGrande(x, y + 2, 165, 75, 0);
			img.pintarPixelGrande(x + 2, y + 2, 165, 75, 0);
		}
	}

	img.guardar("mapa.ppm");
}


