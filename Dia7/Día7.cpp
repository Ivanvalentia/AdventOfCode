#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct Punto{long x, y; };

struct Tipo{
    int tipo; //0 = absoluta, 1 = relativa y 2 = punto medio
    Punto p;
};

string leerLinea(int nLinea) {
    string linea;
    int i = 1;
    while (getline(cin, linea)) {
        if (i == nLinea) {
            return linea;
            break;
        }
        i++;
    }
}

string leerPalabra(int nLinea, int nPalbra) {
    stringstream ss(linea);
    string palabra;

    for (int i=0; i < nPalabra; i++){
        ss >> palabra;
    }

    return palabra;
}

Punto resolver(int nLinea = 0; int nPalabra = 0) {
    Tipo inst;

    if (leerPalabra(nLinea, 2) == "at") {
        inst.tipo = 0;
        inst.p.x = stol(leerPalabra(nLinea, 3));
        inst.p.y = stol(leerPalabra(nLinea, 4));

        return inst.p;
    }

    if (leerPalabra(nLinea, 2) == "between") {

    } else {
        inst.tipo = 1;
        inst.p.x = stol(leerPalabra(nLinea, 2)) + resolver(nLinea++);
        inst.p.y = stol(leerPalabra(nLinea, 3)) + resolver(nLinea++);

        return inst.p;
    }
    
}