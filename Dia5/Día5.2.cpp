#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
using namespace std;

vector<string> botones;
set<int> nuevos = {0};
set<int> alcanzados = {0};
set<int> siguiente = {0};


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
        int pos = 1;

        while (valor > 0) {
            residuo = valor % 8;
            resultado = resultado + residuo * pos;
            pos = pos * 10;
            valor = valor / 8;
        }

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

int pBotonLimite(int valor, const string& boton){
    int resultado = pBoton(valor, boton);

    if (resultado > 9999) {
        return valor;
    }
    return resultado;
}

set<int> vSolucion(set<int> vEntrada = {0}) {
    set<int> vSalida;

    for (int valor : vEntrada) {
        for (int j = 0; j < (int)botones.size(); j++) {
           vSalida.insert(pBotonLimite(valor, botones[j]));
        }
    }

    return vSalida;
}


int main() {
    leerBoton();

    while (!nuevos.empty()) {
        siguiente = vSolucion(nuevos);
        nuevos.clear();

        for (int n : siguiente) {
            if (alcanzados.count(n) == 0) {
                alcanzados.insert(n);
                nuevos.insert(n);
            }
        }
    }

    int suma2 = 0;
    for (int n : alcanzados) {
        suma2 = suma2 + n;
    }

    cout << "SUMA PARTE 2: " << suma2 << endl;
}