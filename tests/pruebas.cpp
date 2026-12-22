#include <cassert>
#include <iostream>
#include "../src/grafo.h"
#include "../src/dijkstra.h"
#include "../src/quedamos.h"

// Grafo de ejemplo de 7 nodos. Resultado esperado desde el nodo 1:
//   Nodo: 1  2  3   4  5  6  7
//   D:    0  1  12  5  4  5  2
//   P:    1  1  5   7  7  7  2
void pruebaEjemplo() {
    Grafo G(7);
    G.insertarArista(1, 2, 1);
    G.insertarArista(1, 7, 4);
    G.insertarArista(2, 4, 8);
    G.insertarArista(2, 7, 1);
    G.insertarArista(3, 1, 2);
    G.insertarArista(3, 7, 1);
    G.insertarArista(4, 6, 1);
    G.insertarArista(5, 3, 8);
    G.insertarArista(6, 5, 2);
    G.insertarArista(7, 4, 3);
    G.insertarArista(7, 5, 2);
    G.insertarArista(7, 6, 3);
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
    vector<int> rutaEsperada = {1, 2, 7, 5, 3};
    assert(ruta == rutaEsperada);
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

// Dos amigos y dos sitios (en los cruces 1 y 2):
//   sitio A: los dos tardan 10        -> máximo 10, suma 20
//   sitio B: uno tarda 2 y el otro 15 -> máximo 15, suma 17
// El criterio justo elige A y el eficiente elige B
// El amigo 1 va a pie y el amigo 2 en coche, así que cada uno mira el cruce
// del sitio en su grafo
void pruebaElegirSitio() {
    vector<Amigo> amigos(2);
    amigos[0].modo = PIE;
    amigos[1].modo = COCHE;
    vector<Sitio> sitios(2);
    sitios[0].nodo[PIE] = 1;
    sitios[0].nodo[COCHE] = 1;
    sitios[1].nodo[PIE] = 2;
    sitios[1].nodo[COCHE] = 2;
    vector<vector<double>> tiempos = {{0, 10, 2}, {0, 10, 15}};
    assert(elegirSitio(sitios, amigos, tiempos, true) == 0);
    assert(elegirSitio(sitios, amigos, tiempos, false) == 1);

    double maximo, suma;
    tiemposSitio(sitios[1], amigos, tiempos, maximo, suma);
    assert(maximo == 15 && suma == 17);

    // Hay solo dos sitios, así que aunque se pidan 5 salen 2, de mejor a peor
    vector<int> mejores = mejoresSitios(sitios, amigos, tiempos, false, 5);
    vector<int> mejoresEsperados = {1, 0};
    assert(mejores == mejoresEsperados);
}

int main() {
    pruebaElegirSitio();
    pruebaEjemplo();
    pruebaNoAlcanzable();
    pruebaMismosTiempos("data/murcia_pie.graph");
    pruebaMismosTiempos("data/murcia_coche.graph");
    cout << "Todas las pruebas correctas" << endl;
}
