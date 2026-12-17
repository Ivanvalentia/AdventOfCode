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

vector<int> vSolucion(vector<int> vEntrada = {0}) {
    vector<int> vSalida;
    int resultado, residuo, aux;
    string numero, nfuera, ndentro;

    for (int i = 0; i < vEntrada.size(); i++) {
        for (int j = 0; j < botones.size(); j++) {
            if (botones[j] == "[bksp]") {
                resultado = vEntrada[i] /10;
                vSalida.push_back(resultado);
            }

            else if (botones[j] == "[oct]") {
                vSalida.push_back(0);
                resultado = vEntrada[i];

                while (resultado < 8) {
                    resultado = resultado / 8;
                    residuo = resultado % 8;

                    aux = vSalida[i];
                    while (aux > 0) {
                        residuo = residuo *10;
                        aux = aux /10;
                    }

                    vSalida[i] = vSalida[i] + residuo;
                }

                aux = vSalida[i];
                while (aux > 0) {
                    resultado = resultado *10;
                    aux = aux /10;
                }

                vSalida[i] = vSalida[i] + resultado;
            }

            else if (botones[j].find("/") != string::npos) {
                aux = stoi(texto.substr(2, botones[j].size() - 3));
                resultado = vEntrada[i] /aux;
                vSalida.push_back(resultado);
            }

            else if (botones[j].find("*") != string::npos) {
                aux = stoi(texto.substr(2, botones[j].size() - 3));
                resultado = vEntrada[i] *aux;
                vSalida.push_back(resultado);
            }

            else if (botones[j].find("-") != string::npos) {
                ndentro = botones[j].substr(1, botones[j].find("-") - 1);
                nfuera = botones[j].substr(botones[j].find(">") + 1, botones[j] - botones[j].find("-") - 3);
                numero = to_string(vEntrada[i]);
                
                for (int k = 0; k < numero.size(); k++) {
                    if (numero[k] == nfuera) {
                        numero[k] = ndentro;
                    }
                }
                vSalida.push_back(stoi(numero));
            }

            else {
                aux = botones[j];
                resultado = stoi(botones[j].substr(1, botones[j].size() - 2));
                residuo = vEntrada[i];

                while (aux < 0) {
                    residuo = residuo *10;
                    aux = aux /10;
                }

                vSalida.push_back(residuo + resultado); 
            }
        }
    }
    return vSalida;
}
