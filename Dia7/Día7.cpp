
// Advent of Code 2026 - Día 7

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "BSNode.h"
#include "ArbolUbicaciones.h"
using namespace std;

vector<string> lineas;   // líneas del input

// Lee el fichero y guarda cada línea en el vector lineas.
bool leerInput(const string& ruta) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return false;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            lineas.push_back(linea);
        }
    }
    return true;
}

// Devuelve la palabra en el posición nPalabra de una línea.
string leerPalabra(const string& linea, int nPalabra) {
    string palabra;
    stringstream ss(linea);

    for (int i = 0; i < nPalabra; i++) {
        ss >> palabra;
    }

    return palabra;
}

// Devuelve el número de la línea que empieza por "nombre", si no encuentra nada devuelve -1.
int buscarLinea(const string& nombre) {
    for (int i = 0; i < (int)lineas.size(); i++) {
        if (leerPalabra(lineas[i], 1) == nombre) {
            return i;
        }
    }
    return -1;
}

// Convierte el texto de coordenas en un Punto.
Punto leerPunto(const string& coordenadas) {
    int coma = (int)coordenadas.find(',');
    Punto p;

    p.x = stol(coordenadas.substr(0, coma));
    p.y = stol(coordenadas.substr(coma + 1));

    return p;
}

// Construye el subárbol de la ubicación definida en la línea
BSNode<Ubicacion>* construir(int nLinea) {
    Ubicacion u;
    string Punto1, Punto2;
    int P1Linea, P2Linea;

    if (nLinea == -1) {
        throw runtime_error("Una ubicacion necesaria no esta definida en el input");
    }

    u.nombre = leerPalabra(lineas[nLinea], 1);

    if (leerPalabra(lineas[nLinea], 3) == "at") {
        // Caso base
        Punto1 = leerPalabra(lineas[nLinea], 4);     // coordenadas
        u.tipo = 0;
        u.p = leerPunto(Punto1);
        return new BSNode<Ubicacion>(u);
    }

    if (leerPalabra(lineas[nLinea], 3) == "between") {
        // Punto medio -> uno por extremo.
        Punto1 = leerPalabra(lineas[nLinea], 4);     // primer extremo
        Punto2 = leerPalabra(lineas[nLinea], 6);     // segundo extremo

        P1Linea = buscarLinea(Punto1);
        P2Linea = buscarLinea(Punto2);

        u.tipo = 2;
        u.p = {0, 0};
        return new BSNode<Ubicacion>(u, construir(P1Linea), construir(P2Linea));

    } else {
        // Relativa -> un hijo
        Punto1 = leerPalabra(lineas[nLinea], 3);     // desplazamiento
        Punto2 = leerPalabra(lineas[nLinea], 5);     // origen

        P2Linea = buscarLinea(Punto2);

        u.tipo = 1;
        u.p = leerPunto(Punto1);
        return new BSNode<Ubicacion>(u, construir(P2Linea));
    }
}

int main(int argc, char* argv[]) {
    string ruta = "input.txt";     // fichero por defecto

    // Ruta indicada en la línea de comandos.
    if (argc > 1) {
        ruta = argv[1];
    }

    if (!leerInput(ruta)) {
        cout << "Error: no se pudo abrir " << ruta << endl;
        return 1;
    }

    int lineaShovel = buscarLinea("SHOVEL");
    if (lineaShovel == -1) {
        cout << "No existe SHOVEL en el input" << endl;
        return 1;
    }

    // Se construye el árbol con SHOVEL como raíz.
    ArbolUbicaciones arbol(construir(lineaShovel));
    Punto SHOVEL = arbol.resolver();

    cout << "Nodos del arbol: " << arbol.size() << endl;
    cout << "SHOVEL: " << SHOVEL.x << "," << SHOVEL.y << endl;

    return 0;
}
