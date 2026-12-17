#include <iostream>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <cmath>

using namespace std;

unordered_map<int, vector<int>> grafo;


unordered_map<int, int> bfs(int origen) {
    unordered_map<int, int> dist;
    queue<int> q;

    dist[origen] = 0;
    q.push(origen);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : grafo[u]) {
            if (dist.find(v) == dist.end()) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}


int main() {
    ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        printf("Error al abrir input.txt\n");
        return 1;
    }

    string linea;
    while (getline(archivo, linea)) {

        if (linea.empty()) {
            continue;
        }

        int guion = linea.find('-');
        int u = stoi(linea.substr(0, guion));
        string vecinosStr = linea.substr(guion + 1);
        stringstream ss(vecinosStr);
        string numStr;


        while (getline(ss, numStr, ',')) {
            int v = stoi(numStr);
            grafo[u].push_back(v);
            grafo[v].push_back(u);
        }
    }
    archivo.close();

    int total_Nodos = grafo.size();
    int N = round(sqrt(total_Nodos));

    vector<int> esquinas;
    for (auto &par : grafo) {
        if (par.second.size() == 2) {
            esquinas.push_back(par.first);
        }
    }


    vector<unordered_map<int, int>> distEsquinas;
    for (int esq : esquinas) {
        distEsquinas.push_back(bfs(esq));
    }

    int centro = -1;
    int distObjetivo = N - 1;

    for (auto &par : grafo) {
        int u = par.first;
        bool EsCentro = true;
        for (int i = 0; i < 4; i++) {
            if (distEsquinas[i][u] != distObjetivo) {
                EsCentro = false;
                break;
            }
        }
        if (EsCentro) {
            centro = u;
            break;
        }
    }

    printf("ID del nodo central: %d\n", centro);

    return 0;
}