#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Punto{long x, y; };

struct Tipo{
    int tipo; //0 = absoluta, 1 = relativa y 2 = punto medio
    Punto p;
};

vector<string> lineas;

void leerInput() {
    string linea;

    while (getline(cin, linea)) {
        if(!linea.empty()) {
            lineas.push_back(linea);
        }
    }
}

string leerPalabra(const string& linea, int nPalabra) {
    string palabra;
    stringstream ss(linea);

    for (int i=0; i < nPalabra; i++){
        ss >> palabra;
    }

    return palabra;
}

int buscarLinea(const string& nombre) {
    for (int i = 0; i < (int)lineas.size(); i++) {
        if (leerPalabra(lineas[i], 1) == nombre) {
            return i;
        }
    }
    return -1;
}

Punto leerPunto(const string& coordenadas) {
    int coma = (int)coordenadas.find(',');
    Punto p;

    p.x = stol(coordenadas.substr(0, coma));
    p.y = stol(coordenadas.substr(coma + 1));

    return p;
}

Punto resolver(int nLinea) {
    Tipo inst;

    string Punto1, Punto2;
    string PuntoComp;
    int P1Linea, P2Linea;
    Punto Coordenadas1, Coordenadas2;

    if (leerPalabra(lineas[nLinea], 3) == "at") {
        inst.tipo = 0;
        
        Punto1 = leerPalabra(lineas[nLinea], 4);
        inst.p = leerPunto(Punto1);
        return inst.p;
    }

    if (leerPalabra(lineas[nLinea], 3) == "between") {
        inst.tipo = 2;

        Punto1 = leerPalabra(lineas[nLinea], 4);
        Punto2 = leerPalabra(lineas[nLinea], 6);

        P1Linea = buscarLinea(Punto1);
        P2Linea = buscarLinea(Punto2);

        Coordenadas1 = resolver(P1Linea);
        Coordenadas2 = resolver(P2Linea);

        inst.p.x = (Coordenadas1.x + Coordenadas2.x)/2;
        inst.p.y = (Coordenadas1.y + Coordenadas2.y)/2;

        return inst.p;

    } else {
        inst.tipo = 1;

        Punto1 = leerPalabra(lineas[nLinea], 3); //Coordenas que hay que sumar al vectot
        Punto2 = leerPalabra(lineas[nLinea], 5); //Nombre del vector

        P2Linea = buscarLinea(Punto2);

        Coordenadas1 = leerPunto(Punto1);
        Coordenadas2 = resolver(P2Linea);

        inst.p.x = Coordenadas1.x + Coordenadas2.x;
        inst.p.y = Coordenadas1.y + Coordenadas2.y;
        return inst.p;
    }
    
}

int main() {
    leerInput();

    int lineaShovel = buscarLinea("SHOVEL");
    Punto SHOVEL = resolver(lineaShovel);

    cout << "SHOVEL: " << SHOVEL.x << "," << SHOVEL.y << endl;

    return 0;
}