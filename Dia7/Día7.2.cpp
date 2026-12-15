#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Punto{long x, y; };

struct Instr {
    int tipo; //0 = absoluta, 1 = relativa y 2 = punto medio
    string nombre;
    string a, b; //a -> origen desplazamiento relativa. a y b -> puntos del punto medio
    Punto p; // cordeenadas de la absoluta. desplazamiento de la relativa.
};

vector<Instr> instrucciones;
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
    while (i < (int)lineas.size()) {
        if (leerPalabra(lineas[i], 1) == nombre) {
            return i;
        }
        i++;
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

vector<int> buscarPunto(const string& nPunto) {
    vector<int> puntos;

    for (int i = 0; i < (int)instrucciones.size(), i++) {
        if (instrucciones[i].nombre == nPunto || instrucciones[i].a == nPunto || instrucciones[i].b == nPunto) {
            puntos.push_back(i);
        }
    }
    return puntos;
}

void identificarInstr() {
    Instr puntos;

    for (int nLinea = 0; nLinea < (int)lineas.size(); nLinea++) {
        puntos.nombre = leerPalabra(lineas[nLinea], 1);

        if (leerPalabra(lineas[nLinea], 3) == "at") {
            puntos.tipo = 0;
            puntos.p = leerPunto(leerPalabra(lineas[nLinea], 4));
            instrucciones.push_back(puntos);

        } else if (leerPalabra(lineas[nLinea], 3) == "between") {
            puntos.tipo = 2;
            puntos.a = leerPalabra(lineas[nLinea], 4);
            puntos.b = leerPalabra(lineas[nLinea], 6);
            instrucciones.push_back(puntos);

        } else {
            puntos.tipo = 1;
            puntos.a = leerPalabra(lineas[nLinea], 5);
            puntos.p = leerPunto(leerPalabra(lineas[nLinea], 3));
            instrucciones.push_back(puntos);
        }
    }
}

Punto resolver(int punt) {
    vector<int> pos;
    int i;

    string Punto1, Punto2;
    string PuntoComp;
    int P1Linea, P2Linea;
    Punto Coordenadas1, Coordenadas2;

    if (instrucciones[punt].tipo == 0) {
        return instrucciones[punt].p;
    }

    if (instrucciones[punt].tipo == 1) {
        pos = buscarPunto(instrucciones[punt].a);

        while (i < (int)pos.size()) {
            if (pos[i] == punt) {
                pos.erase(pos.begin() + i);
            }
        }

        Coordenadas1 = leerPunto(Punto1);
        Coordenadas2 = resolver(P2Linea);
    }
}



int main() {
    leerInput();
    identificarInstr();

    /*int lineaShovel = buscarLinea("X");
    if (lineaShovel == -1) {
        cout << "No existe X en el input" << endl;
        return 1;
    }

    Punto SHOVEL = resolver(lineaShovel);
    cout << "X: " << SHOVEL.x << "," << SHOVEL.y << endl;

    return 0; */
}