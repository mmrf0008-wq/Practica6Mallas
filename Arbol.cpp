#include "Arbol.h"

/**
 * @brief Constructor por defecto de la clase Arbol.
 * Inicializa los atributos numéricos a 0, las cadenas vacías y los punteros a nullptr.
 */
Arbol::Arbol(): assetnum(""),num_parque(0),num_distrito(0),
                nombre_distrito(""),num_barrio(0),nombre_barrio(""),
                coordenadas(0,0),perimetro(0),altura(0),especie_arbol(nullptr),isInto(nullptr)
{
}

/**
 * @brief Constructor parametrizado completo de la clase Arbol.
 * @param assetnum Identificador único del árbol.
 * @param num_parque Número del parque donde se ubica el árbol.
 * @param num_distrito Número del distrito.
 * @param nombre_distrito Nombre del distrito.
 * @param num_barrio Número del barrio.
 * @param nombre_barrio Nombre del barrio.
 * @param coord Coordenadas geográficas UTM del árbol.
 * @param perimetro Perímetro del tronco del árbol.
 * @param altura Altura del árbol.
 * @param especie Puntero a la especie del árbol (el árbol pasa a ser su propietario y la libera en el destructor).
 * @param isInto Puntero al parque al que pertenece el árbol (puede ser nullptr).
 */
Arbol::Arbol(const string &assetnum, int num_parque, int num_distrito, const string &nombre_distrito, int num_barrio,
    const string &nombre_barrio, const UTM &coord, float perimetro, float altura, Especie* especie, Parque* isInto):
        assetnum(assetnum),num_parque(num_parque),num_distrito(num_distrito),nombre_distrito(nombre_distrito),
        num_barrio(num_barrio),nombre_barrio(nombre_barrio),coordenadas(coord),perimetro(perimetro),altura(altura),
        especie_arbol(especie), isInto(isInto)
{
}

/**
 * @brief Constructor de copia de la clase Arbol.
 * @param orig Objeto Arbol de origen a copiar.
 */
Arbol::Arbol(const Arbol &orig): assetnum(orig.assetnum),num_parque(orig.num_parque),num_distrito(orig.num_distrito),
                                nombre_distrito(orig.nombre_distrito),num_barrio(orig.num_barrio),
                                nombre_barrio(orig.nombre_barrio),coordenadas(orig.coordenadas),perimetro(orig.perimetro),
                                altura(orig.altura),isInto(orig.isInto)
{
	especie_arbol= new Especie(*orig.especie_arbol);
}

/**
 * @brief Constructor parametrizado de la clase Arbol sin punteros asociados.
 * @param assetnum Identificador único del árbol.
 * @param num_parque Número del parque donde se ubica el árbol.
 * @param num_distrito Número del distrito.
 * @param nombre_distrito Nombre del distrito.
 * @param num_barrio Número del barrio.
 * @param nombre_barrio Nombre del barrio.
 * @param coord Coordenadas geográficas UTM del árbol.
 * @param perimetro Perímetro del tronco del árbol.
 * @param altura Altura del árbol.
 */
Arbol::Arbol(const string &assetnum, int num_parque, int num_distrito, const string &nombre_distrito, int num_barrio,
	const string &nombre_barrio, const UTM &coord, float perimetro, float altura):
		assetnum(assetnum),num_parque(num_parque),num_distrito(num_distrito),nombre_distrito(nombre_distrito),
		num_barrio(num_barrio),nombre_barrio(nombre_barrio),coordenadas(coord),perimetro(perimetro),altura(altura)
{
}

/**
 * @brief Destructor de la clase Arbol.
 * Reinicia los miembros a valores por defecto y libera la memoria asignada a la especie.
 */
Arbol::~Arbol() {
    this->assetnum = "";
    this->num_parque = 0;
    this->num_distrito = 0;
    this->nombre_distrito = "";
    this->num_barrio = 0;
    this->nombre_barrio = "";
    this->coordenadas.setx(0);
    this->coordenadas.sety(0);
    this->perimetro = 0;
    this->altura = 0;
	if(especie_arbol) {
		delete especie_arbol;
		especie_arbol = nullptr;
	}
    if (isInto) {
        isInto = nullptr;
    }

}

/**
 * @brief Sobrecarga del operador de asignación.
 * @param arbol Objeto Arbol a asignar.
 * @return Referencia al objeto actual modificado.
 */
Arbol & Arbol::operator=(const Arbol &arbol) {
    if (this != &arbol) {

        delete especie_arbol;
        especie_arbol = nullptr;

	      if(arbol.especie_arbol) {
    		   this->especie_arbol = new Especie(*arbol.especie_arbol);
	      }

        this->assetnum = arbol.assetnum;
        this->num_parque = arbol.num_parque;
        this->num_distrito = arbol.num_distrito;
        this->nombre_distrito = arbol.nombre_distrito;
        this->num_barrio = arbol.num_barrio;
        this->nombre_barrio = arbol.nombre_barrio;
        this->coordenadas = arbol.coordenadas;
        this->perimetro = arbol.perimetro;
        this->altura = arbol.altura;

    }
    return *this;
}

/**
 * @brief Sobrecarga del operador mayor que (>). Compara según el identificador assetnum.
 * @param arbol Objeto Arbol con el cual comparar.
 * @return true si el assetnum del árbol actual es alfabéticamente mayor, false en caso contrario.
 */
bool Arbol::operator>(const Arbol &arbol) {
    return this->assetnum > arbol.assetnum;
}

/**
 * @brief Sobrecarga del operador menor que (<). Compara según el identificador assetnum.
 * @param arbol Objeto Arbol con el cual comparar.
 * @return true si el assetnum del árbol actual es alfabéticamente menor, false en caso contrario.
 */
bool Arbol::operator<(const Arbol &arbol) {
    return this->assetnum < arbol.assetnum;
}

/**
 * @brief Sobrecarga del operador de igualdad (==). Compara dos árboles según su identificador único (assetnum).
 * @param arbol Objeto Arbol con el cual comparar.
 * @return true si ambos árboles tienen el mismo assetnum, false en caso contrario.
 */
bool Arbol::operator==(const Arbol &arbol) {
	return (this->assetnum == arbol.assetnum) ;
}

/**
 * @brief Establece la especie asociada al árbol.
 * @param e Puntero al objeto Especie.
 */
void Arbol::setEspecie(Especie *e) {
    this->especie_arbol = e;
}

/**
 * @brief Obtiene el código de la especie asociada al árbol.
 * @return Cadena con el código de la especie.
 */
string Arbol::getCodigoEspecie() const {
    return especie_arbol->get_codigo_especie();
}

/**
 * @brief Obtiene el tipo de planta de la especie del árbol en formato cadena.
 * @return Cadena con la representación textual del tipo de planta.
 */
string Arbol::getTipoEspecie() const {
    return Especie::tptostring(this->especie_arbol->get_tipo_planta());
}

/**
 * @brief Obtiene la especie asociada al árbol.
 * @return Puntero al objeto Especie del árbol (puede ser nullptr).
 */
Especie* Arbol::getEspecie() const {
    return especie_arbol;
}

/**
 * @brief Obtiene el número de distrito en el que se ubica el árbol.
 * @return Número de distrito.
 */
int Arbol::getNumDistrito() const {
    return num_distrito;
}

/**
 * @brief Establece el parque al que pertenece el árbol.
 * @param parque Puntero al parque.
 */
void Arbol::setParque(Parque *parque) {
    this->isInto = parque;
}

/**
 * @brief Obtiene el parque al que pertenece el árbol.
 * @return Puntero al parque, o nullptr si el árbol no está asociado a ninguno.
 */
Parque * Arbol::getParque() const {
    return isInto;
}

/**
 * @brief Obtiene el número de barrio en el que se ubica el árbol.
 * @return Número de barrio.
 */
int Arbol::get_num_barrio() const {
	return num_barrio;
}

/**
 * @brief Establece el número de barrio del árbol.
 * @param num_barrio Nuevo número de barrio.
 */
void Arbol::set_num_barrio(int num_barrio) {
	this->num_barrio = num_barrio;
}

/**
 * @brief Obtiene el nombre del barrio en el que se ubica el árbol.
 * @return Cadena con el nombre del barrio.
 */
string Arbol::get_nombre_barrio() const {
    return this->nombre_barrio;
}

/**
 * @brief Obtiene el parque al que pertenece el árbol (equivalente a getParque()).
 * @return Puntero al parque, o nullptr si no está asociado a ninguno.
 */
Parque * Arbol::get_is_into() const {
	return isInto;
}

/**
 * @brief Establece el parque al que pertenece el árbol (equivalente a setParque()).
 * @param is_into Puntero al parque.
 */
void Arbol::set_is_into(Parque *is_into) {
	isInto = is_into;
}


/**
 * @brief Obtiene el nombre común de la especie del árbol.
 * @return Cadena con el nombre común de la especie.
 */
string Arbol::getNombreComun() const {
    return especie_arbol->get_nombre_comun();
}

/**
 * @brief Establece el identificador único del árbol (assetnum).
 * @param asNum Nuevo código identificador.
 */
void Arbol::setAsNum(const string &asNum) {
    this->assetnum= asNum;
}
/**
 * @brief Obtiene la altura del árbol.
 * @return Valor flotante con la altura en metros.
 */
float Arbol::get_altura() const {
    return altura;
}

/**
 * @brief Obtiene el número de identificador de asset del árbol.
 * @return Cadena con el número de asset.
 */
string Arbol::getAssetNum() const {return this->assetnum;
}

/**
 * @brief Obtiene el identificador del parque al que pertenece el árbol.
 * @return Entero con el número de parque.
 */
int Arbol::get_num_parque() const {
	return num_parque;
}
/**
 * @brief Obtiene el nombre científico de la especie del árbol.
 * @return Cadena con el nombre científico consultado en el objeto Especie asociado.
 */

string Arbol::getNombreCientifico() const {return this->especie_arbol->get_nombre_cientifico();
}

/**
 * @brief Obtiene el nombre del distrito en el que se ubica el árbol.
 * @return Cadena con el nombre del distrito.
 */
string Arbol::getNombreDistrito() const {
    return nombre_distrito;
}

void Arbol::set_nombre_distrito(const string &nombre_distrito) {
	this->nombre_distrito = nombre_distrito;
}

/**
 * @brief Obtiene las coordenadas geográficas UTM del árbol.
 * @return Objeto UTM con las coordenadas (X, Y) del árbol.
 */
UTM Arbol::getCoordenadas() const {
    return coordenadas;
}

float Arbol::getAltura() const {
    return altura;
}

void Arbol::setAltura(const float &altura) {
    this->altura = altura;
}

float Arbol::getPerimetro() const {
    return perimetro;
}

void Arbol::setPerimetro(const float &perimetro) {
    this->perimetro = perimetro;
}
