
//
//  Created by Antonio Rueda y Lidia Ortega 
//

#include <sstream>
#include <fstream>
#include <string>
#include "img.h"

using namespace std;

/**
 * @brief Escribe un color en un flujo de salida con el formato (r, g, b).
 * @param os Flujo de salida.
 * @param color Color que se va a escribir.
 * @return El propio flujo, para poder encadenar escrituras.
 */
ostream& operator<<(ostream& os, const RGBColor& color) {
    os << "(" << (int)color.rojo() << ", " << (int)color.verde() << ", " << (int)color.azul() << ")";
    return os;
}

/**
 * @brief Crea una imagen del tamaño indicado con todos los píxeles en negro.
 * @param filas Alto de la imagen en píxeles.
 * @param columnas Ancho de la imagen en píxeles.
 */
Img::Img(int filas, int columnas) {
    this->filas = filas;
    this->columnas = columnas;
    pixels = new RGBColor[filas * columnas];
}

/**
 * @brief Crea una imagen del tamaño indicado rellena de un color.
 * @param filas Alto de la imagen en píxeles.
 * @param columnas Ancho de la imagen en píxeles.
 * @param color Color de fondo.
 */
Img::Img(int filas, int columnas, RGBColor& color) {
    this->filas = filas;
    this->columnas = columnas;
    pixels = new RGBColor[filas * columnas];
    for (int i = 0; i < filas * columnas; i++) pixels[i] = color;
}

/**
 * @brief Crea una imagen leyendo un fichero PPM en formato P6.
 * @param fileName Ruta del fichero.
 * @pre El fichero tiene una línea de comentario tras "P6" y un rango de color de 255.
 * @throws ErrorLecturaFichero Si no se puede abrir el fichero.
 * @throws ErrorFormatoFichero Si la cabecera no es válida.
 */
Img::Img(const string& fileName) {
    ifstream f(fileName.c_str(), ios::binary);

    if (!f) throw ErrorLecturaFichero();

    string tmp;
    stringstream stmp;

    // Leer cabecera
    getline(f, tmp);
    if (tmp != "P6") throw ErrorFormatoFichero();

    // Leer descripci�n programa generador
    getline(f, tmp);

    // Leer n�mero de filas
    f >> tmp;
    stmp.str(tmp);
    if (!(stmp >> columnas)) throw ErrorFormatoFichero();

    // Leer n�mero de columnas
    f >> tmp;
    stmp.clear();
    stmp.str(tmp);
    if (!(stmp >> filas)) throw ErrorFormatoFichero();
    getline(f, tmp);

    // Leer rango de color
    int tamColor;
    f >> tmp;
    stmp.clear();
    stmp.str(tmp);
    if (!(stmp >> tamColor) || (tamColor != 255)) throw ErrorFormatoFichero();
    getline(f, tmp);

    // Leer pixels
    int numPixels;
    pixels = new RGBColor[numPixels = filas * columnas];
    RGBColor* auxPixel = pixels;
    unsigned char rgb[3];

    while (numPixels--) {
        f.read((char*)rgb, 3);
        *(auxPixel++) = RGBColor(rgb[0], rgb[1], rgb[2]);
    }
}

/**
 * @brief Guarda la imagen en un fichero PPM en formato P6.
 * @param fileName Ruta del fichero de salida. Si existe, se sobrescribe.
 * @throws ErrorEscrituraFichero Si no se puede abrir el fichero.
 */
void Img::guardar(const string& fileName) {
    ofstream f(fileName.c_str(), ios::binary);

    if (!f) throw ErrorEscrituraFichero();

    f << "P6" << endl;
    f << "# Generada por clase Img" << endl;
    f << columnas << " " << filas << endl;
    f << 255 << endl;

    int numPixels = filas * columnas;
    RGBColor* auxPixel = pixels;
    unsigned char rgb[3];

    while (numPixels--) {
        rgb[0] = auxPixel->rojo();
        rgb[1] = auxPixel->verde();
        rgb[2] = auxPixel->azul();
        f.write((char*)rgb, 3);
        ++auxPixel;
    }
}

/**
 * @brief Dibuja el borde de un rectángulo, sin rellenarlo.
 * @param xmin Columna inicial.
 * @param ymin Fila inicial.
 * @param xmax Columna final (no incluida).
 * @param ymax Fila final (no incluida).
 * @param r Componente roja.
 * @param g Componente verde.
 * @param b Componente azul.
 * @pre Las coordenadas están dentro de la imagen; no se comprueban los límites.
 */
void Img::pintarRecuadro(int xmin, int ymin, int xmax, int ymax, int r, int g, int b) {
    if (xmin > xmax) swap(xmin, ymax);
    if (ymin > ymax) swap(ymin, ymax);

    for (int i = xmin; i < xmax; ++i) {
        pintarPixel(i, ymin, r, g, b);
        pintarPixel(i, ymax - 1, r, g, b);
    }

    for (int i = ymin; i < ymax; ++i) {
        pintarPixel(xmin, i, r, g, b);
        pintarPixel(xmax - 1, i, r, g, b);
    }
}
