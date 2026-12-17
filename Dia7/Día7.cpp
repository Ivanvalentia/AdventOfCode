#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Punto{long x, y; };

template <typename T>
class BSNode {
    public:
        T elem;
        BSNode<T>* left;
        BSNode<T>* right;

        BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr) {
            this->elem = elem;
            this->left = left;
            this->right = right;
        }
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

BSNode<Punto>* resolver(int nLinea) {
    Punto res;

    string Punto1, Punto2;
    string PuntoComp;
    int P1Linea, P2Linea;
    Punto Coordenadas1, Coordenadas2;
    BSNode<Punto> *Nodo1, *Nodo2;

    if (leerPalabra(lineas[nLinea], 3) == "at") {
        Punto1 = leerPalabra(lineas[nLinea], 4);
        res = leerPunto(Punto1);
        return new BSNode<Punto>(res);
    }

    if (leerPalabra(lineas[nLinea], 3) == "between") {
        Punto1 = leerPalabra(lineas[nLinea], 4);
        Punto2 = leerPalabra(lineas[nLinea], 6);

        P1Linea = buscarLinea(Punto1);
        P2Linea = buscarLinea(Punto2);

        Nodo1 = resolver(P1Linea);
        Nodo2 = resolver(P2Linea);

        Coordenadas1 = Nodo1->elem;
        Coordenadas2 = Nodo2->elem;

        res.x = (Coordenadas1.x + Coordenadas2.x)/2;
        res.y = (Coordenadas1.y + Coordenadas2.y)/2;

        return new BSNode<Punto>(res, Nodo1, Nodo2);

    } else {
        Punto1 = leerPalabra(lineas[nLinea], 3); //Coordenas que hay que sumar al vector
        Punto2 = leerPalabra(lineas[nLinea], 5); //Nombre del vector

        P2Linea = buscarLinea(Punto2);

        Coordenadas1 = leerPunto(Punto1);
        Nodo1 = resolver(P2Linea);
        Coordenadas2 = Nodo1->elem;

        res.x = Coordenadas1.x + Coordenadas2.x;
        res.y = Coordenadas1.y + Coordenadas2.y;
        return new BSNode<Punto>(res, Nodo1);
    }
    
}

void borrar(BSNode<Punto>* n) {
    if (n != nullptr) {
        borrar(n->left);
        borrar(n->right);
        delete n;
    }
}

int main() {
    leerInput();

    int lineaShovel = buscarLinea("SHOVEL");
    if (lineaShovel == -1) {
        cout << "No existe SHOVEL en el input" << endl;
        return 1;
    }

    BSNode<Punto>* raiz = resolver(lineaShovel);
    Punto SHOVEL = raiz->elem;
    cout << "SHOVEL: " << SHOVEL.x << "," << SHOVEL.y << endl;

    borrar(raiz);
    return 0;
}