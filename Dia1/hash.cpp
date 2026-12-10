#include <iostream>
#include <cstdio>
#include <fstream>
#include <list>

using namespace std;

struct Nodo {
    int id;
    int rep;
};

class TablaHash {
    int capacidad;
    list<Nodo> *tabla;

public:
    TablaHash(int V);
    void add(int id);
    int multiplicarTop3();

    int primos(int n) {
        if (n <= 1) return 0;
        for (int i = 2; i <= n / 2; i++) {
            if (n % i == 0) return 0;
        }
        return 1;
    }

    int getPrimos(int n) {
        if (n % 2 == 0) n++;
        while (!primos(n)) n += 2;
        return n;
    }

    int funcionHash(int clave) {
        return (clave % capacidad);
    }
};

TablaHash::TablaHash(int c) {
    int tam = getPrimos(c);
    this->capacidad = tam;
    tabla = new list<Nodo>[capacidad];
}

void TablaHash::add(int id) {
    int indice = funcionHash(id);

    for (Nodo &nodo : tabla[indice]) {
        if (nodo.id == id) {
            nodo.rep++; 
            return;
        }
    }

    Nodo nuevo;
    nuevo.id = id;
    nuevo.rep = 1;
    tabla[indice].push_back(nuevo);
}

int TablaHash::multiplicarTop3() {
    Nodo top1 = {0, 0};
    Nodo top2 = {0, 0};
    Nodo top3 = {0, 0};

    for (int i = 0; i < capacidad; i++) {
        for (Nodo actual : tabla[i]) {
            if (actual.rep > top1.rep) {
                top3 = top2;
                top2 = top1;
                top1 = actual;
            } else if (actual.rep > top2.rep) {
                top3 = top2;
                top2 = actual;
            } else if (actual.rep > top3.rep) {
                top3 = actual;
            }
        }
    }

    return top1.id * top2.id * top3.id;
}

int main() {
    ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        printf("Error: No se pudo abrir input.txt\n");
        return 1;
    }

    TablaHash h(1000);

    int id;
    while (archivo >> id) {
        h.add(id);
    }
    archivo.close();

    int resultado = h.multiplicarTop3();
    printf("\n Resultado: %d\n", resultado);

    return 0;
}