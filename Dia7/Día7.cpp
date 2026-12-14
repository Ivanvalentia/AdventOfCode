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

string leerPalabra(int nLinea, int nPalabra) {
    string linea;
    string palabra;

    linea = leerLinea(nLinea);
    stringstream ss(linea);

    for (int i=0; i < nPalabra; i++){
        ss >> palabra;
    }

    return palabra;
}

Punto resolver(int nLinea) {
    Tipo inst;

    string Punto1, Punto2;
    string PuntoComp;
    int P1Linea = 0;
    int P2Linea = 0;

    if (leerPalabra(nLinea, 2) == "at") {
        inst.tipo = 0;
        inst.p.x = stol(leerPalabra(nLinea, 3));
        inst.p.y = stol(leerPalabra(nLinea, 4));

        return inst.p;
    }

    if (leerPalabra(nLinea, 2) == "between") {
        inst.tipo = 2;

        P1Linea = 0;
        P2Linea = 0;

        Punto1 = leerPalabra(nLinea, 3);
        Punto2 = leerPalabra(nLinea, 5);

        while (true) {
            PuntoComp = leerPalabra(P1Linea, 0);
            if (PuntoComp == Punto1){
                break;
            }
            P1Linea++;
        }

        while (true) {
            PuntoComp = leerPalabra(P2Linea, 0);
            if (PuntoComp == Punto2){
                break;
            }
            P2Linea++;
        }

        inst.p = (resolver(P1Linea) + resolver(P2Linea))/2;

        return inst.p;

    } else {
        inst.tipo = 1;

        P1Linea = 0;

        Punto1 = leerPalabra(nLinea, 5);

        while (true) {
            PuntoComp = leerPalabra(P1Linea, 0);
            if (PuntoComp == Punto1){
                break;
            }
            P1Linea++;
        }

        inst.p.x = stol(leerPalabra(nLinea, 2)) + resolver(P1Linea);
        inst.p.y = stol(leerPalabra(nLinea, 3)) + resolver(P1Linea);

        return inst.p;
    }
    
}