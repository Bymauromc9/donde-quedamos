#include <cassert>
#include <iostream>
#include "../src/grafo.h"
#include "../src/dijkstra.h"

// Grafo de ejemplo de 7 nodos. Resultado esperado desde el nodo 1:
//   Nodo: 1  2  3   4  5  6  7
//   D:    0  1  12  5  4  5  2
//   P:    1  1  5   7  7  7  2
void pruebaEjemplo() {
    Grafo G;
    assert(G.leer("data/ejemplo_dijkstra.graph"));
    assert(G.numNodos() == 7);
    assert(G.numAristas() == 12);

    vector<double> Desperado = {0, 0, 1, 12, 5, 4, 5, 2};   // la posición 0 no se usa
    vector<int> Pesperado = {0, 1, 1, 5, 7, 7, 7, 2};
    vector<double> D;
    vector<int> P;

    dijkstra(G, 1, D, P);
    for (int v = 1; v <= 7; v++) {
        assert(D[v] == Desperado[v]);
        assert(P[v] == Pesperado[v]);
    }

    dijkstraMonticulo(G, 1, D, P);
    for (int v = 1; v <= 7; v++) {
        assert(D[v] == Desperado[v]);
        assert(P[v] == Pesperado[v]);
    }

    vector<int> ruta = recuperarCamino(P, 3);
    assert((ruta == vector<int>{1, 2, 7, 5, 3}));
}

// Desde el nodo 1 no se puede llegar al 3
void pruebaNoAlcanzable() {
    Grafo G(3);
    G.insertarArista(1, 2, 5);
    vector<double> D;
    vector<int> P;
    dijkstra(G, 1, D, P);
    assert(D[3] == INFINITO);
    assert(P[3] == -1);
    assert(recuperarCamino(P, 3).empty());
}

// Las dos versiones tienen que dar los mismos tiempos en los mapas de Murcia
void pruebaMismosTiempos(const string& fichero) {
    Grafo G;
    assert(G.leer(fichero));
    int n = G.numNodos();
    int origenes[] = {1, n / 2, n};
    for (int i = 0; i < 3; i++) {
        vector<double> D1, D2;
        vector<int> P1, P2;
        dijkstra(G, origenes[i], D1, P1);
        dijkstraMonticulo(G, origenes[i], D2, P2);
        assert(D1 == D2);
    }
}

int main() {
    pruebaEjemplo();
    pruebaNoAlcanzable();
    pruebaMismosTiempos("data/murcia_pie.graph");
    pruebaMismosTiempos("data/murcia_coche.graph");
    cout << "Todas las pruebas correctas" << endl;
}
