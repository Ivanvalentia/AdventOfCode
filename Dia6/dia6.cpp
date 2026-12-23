#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include "Headers/Graph.h"


// Encuentra el nodo central.

int encontrarCentro(const Graph& g) {
    int totalNodos = g.numVertices();
    int N = std::round(std::sqrt(totalNodos));

    std::vector<int> vertices = g.getVertices();

    // Buscamos las esquinas.

    std::vector<int> esquinas;
    for (int u : vertices) {
        if (g.degree(u) == 2) {
            esquinas.push_back(u);
        }
    }

    // Ejecutamos BFS desde las esquinas.

    std::vector<std::unordered_map<int, int>> distEsquinas;
    for (int esq : esquinas) {
        distEsquinas.push_back(g.bfs(esq));
    }

    // Comprobamos distancias al centro.
    int distObjetivo = N - 1;
    for (int u : vertices) {
        bool esCentro = true;
        for (int i = 0; i < 4; i++) {
            if (distEsquinas[i][u] != distObjetivo) {
                esCentro = false;
                break;
            }
        }
        if (esCentro == true) {
            return u;
        }
    }
    return -1;
}

int main() {
    std::ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir input.txt\n";
        return 1;
    }

    Graph g;
    std::string linea;

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        int guion = linea.find('-');
        int u = std::stoi(linea.substr(0, guion));
        std::string vecinosStr = linea.substr(guion + 1);

        std::stringstream ss(vecinosStr);
        std::string numStr;
        while (std::getline(ss, numStr, ',')) {
            g.addEdge(u, std::stoi(numStr));
        }
    }
    archivo.close();

    std::cout << "ID del nodo central: " << encontrarCentro(g) << "\n";
    return 0;
}