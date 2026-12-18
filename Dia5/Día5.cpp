#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<string> botones;
vector<int> soluciones;
vector<int> solucion1;
vector<int> solucion2;
vector<int> solucion3;

void leerBoton() {
    string boton;
    string linea;

    getline(cin, linea);
    stringstream ss(linea);

    while (ss >> boton) {
        botones.push_back(boton);
    }
}

int pBoton(int valor, const string& boton) {
    int resultado = 0;
    int aux, residuo, flecha;
    string nDentro, nFuera, numero, nresul;


    if (boton == "[bksp]") {
        resultado = valor /10;
        return resultado;
    }

    if (boton == "[oct]") {
        while (valor > 8) {
            valor = valor / 8;
            residuo = valor % 8;

            aux = residuo;
            while (aux > 0) {
                residuo = residuo *10;
                aux = aux /10;
            }

            resultado = resultado + residuo;
        }

        aux = resultado;
        while (aux > 0) {
            valor = valor *10;
            aux = aux /10;
        }

        resultado = resultado + valor;
        return resultado;
    }

    if (boton.find("/") != string::npos) {
        aux = stoi(boton.substr(2, boton.size() - 3));
        resultado = valor /aux;
        return resultado;
    }

    if (boton.find("*") != string::npos) {
        aux = stoi(boton.substr(2, boton.size() - 3));
        resultado = valor *aux;
        return resultado;
    }

    if (boton.find("->") != string::npos) {
        flecha = boton.find("->");
        nDentro = boton.substr(1, flecha - 1);
        nFuera = boton.substr(flecha + 2, boton.size() - flecha - 3);
        numero = to_string(valor);
                
        for (int k = 0; k < (int)numero.size(); k++) {
            if (numero[k] == nDentro[0]) {
                nresul += nFuera;
            } else {
                nresul += numero[k];
            }
        }

        resultado = stoi(nresul);
        return resultado;
    }

    else {
        residuo = stoi(boton.substr(1, boton.size() - 2));
        aux = residuo;

        while (aux > 0) {
            valor = valor *10;
            aux = aux /10;
        }

        resultado = valor + residuo;
        return resultado;
    }
}

vector<int> vSolucion(vector<int> vEntrada = {0}) {
    vector<int> vSalida;

    for (int i = 0; i < (int)vEntrada.size(); i++) {
        for (int j = 0; j < (int)botones.size(); j++) {
           vSalida.push_back(pBoton(vEntrada[i], botones[j]));
        }
    }

    return vSalida;
}


int main() {
    cout << pBoton(26, "[bksp]") << endl;   // 2
    cout << pBoton(118, "[/7]") << endl;    // 16
    cout << pBoton(123, "[*11]") << endl;   // 1353
    cout << pBoton(123, "[oct]") << endl;   // 173
    cout << pBoton(101, "[1->8]") << endl;  // 808
    cout << pBoton(0, "[3]") << endl;       // 3
    cout << pBoton(3, "[3]") << endl;       // 33
    cout << pBoton(0, "[*11]") << endl;     // 0
}