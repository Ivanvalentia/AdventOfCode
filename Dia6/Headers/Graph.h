#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <unordered_map>


class Graph {
private:
    std::unordered_map<int, std::vector<int>> adj;

public:

    // Anyade una arista entre los vertices u y v.

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Devuelve el numero de vertices.

    int numVertices() const {
        return adj.size();
    }

    // Devuelve una lista con los IDs de los vertices

    std::vector<int> getVertices() const {
        std::vector<int> vertices;
        for (const auto& par : adj) {
            vertices.push_back(par.first);
        }
        return vertices;
    }

    // Devuelve el grado de un vertice.

    int degree(int u) const {
        auto it = adj.find(u);
        if (it == adj.end()) return 0;
        return it->second.size();
    }


    // Devuelve un mapa con la distancia minima a cada vertice.

    std::unordered_map<int, int> bfs(int origen) const {
        std::unordered_map<int, int> dist;
        std::queue<int> q;

        dist[origen] = 0;
        q.push(origen);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            auto it = adj.find(u);
            if (it != adj.end()) {
                for (int v : it->second) {
                    if (dist.find(v) == dist.end()) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
        }
        return dist;
    }
};

#endif