#include "dijkstra.h"
#include <algorithm>
#include <queue>

// Todos los tiempos a infinito salvo el del origen, y ningún nodo visitado
static void inicializar(int n, int s, vector<double>& D, vector<int>& P,
                        vector<bool>& T) {
    D.assign(n + 1, INFINITO);
    P.assign(n + 1, -1);
    T.assign(n + 1, false);
    D[s] = 0;
    P[s] = s;
}

void dijkstra(const Grafo& G, int s, vector<double>& D, vector<int>& P) {
    int n = G.numNodos();
    vector<bool> T;           // T[v]: ya se conoce el tiempo mínimo de v
    inicializar(n, s, D, P, T);

    for (int i = 1; i <= n; i++) {
        // Nodo no visitado con menor D
        int v = -1;
        for (int u = 1; u <= n; u++) {
            if (!T[u] && (v == -1 || D[u] < D[v])) {
                v = u;
            }
        }
        T[v] = true;

        // Se mira si pasando por v se llega antes a sus vecinos
        const vector<pair<int, double>>& vecinos = G.adyacentes(v);
        for (size_t k = 0; k < vecinos.size(); k++) {
            int w = vecinos[k].first;
            double coste = vecinos[k].second;
            if (!T[w] && D[v] + coste < D[w]) {
                D[w] = D[v] + coste;
                P[w] = v;
            }
        }
    }
}

// Igual que el metodo anterior, pero los nodos pendientes se guardan en un montículo
// como pares (tiempo, nodo), así el más cercano está siempre arriba.
// Cuando D[w] mejora se mete un par nuevo para w y el antiguo se queda dentro;
// al sacarlo después se ignora porque w ya está visitado
void dijkstraMonticulo(const Grafo& G, int s, vector<double>& D, vector<int>& P) {
    int n = G.numNodos();
    vector<bool> T;
    inicializar(n, s, D, P, T);

    // Montículo de mínimos: con greater saca primero el par de menor tiempo
    priority_queue<pair<double, int>, vector<pair<double, int>>,
                   greater<pair<double, int>>> monticulo;
    monticulo.push(make_pair(0.0, s));

    while (!monticulo.empty()) {
        int v = monticulo.top().second;
        monticulo.pop();
        if (!T[v]) {
            T[v] = true;
            const vector<pair<int, double>>& vecinos = G.adyacentes(v);
            for (size_t k = 0; k < vecinos.size(); k++) {
                int w = vecinos[k].first;
                double coste = vecinos[k].second;
                if (!T[w] && D[v] + coste < D[w]) {
                    D[w] = D[v] + coste;
                    P[w] = v;
                    monticulo.push(make_pair(D[w], w));
                }
            }
        }
    }
}

// Se sube desde t por los padres hasta llegar a s
// y al final se le da la vuelta para que quede de s a t
vector<int> recuperarCamino(const vector<int>& P, int t) {
    vector<int> ruta;
    if (P[t] == -1) {
        return ruta;
    }
    int v = t;
    ruta.push_back(t);
    while (v != P[v]) {
        v = P[v];
        ruta.push_back(v);
    }
    reverse(ruta.begin(), ruta.end());
    return ruta;
}
