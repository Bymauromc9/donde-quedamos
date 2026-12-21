#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <limits>
#include <vector>
#include "grafo.h"
using namespace std;

const double INFINITO = numeric_limits<double>::infinity();


// Busca en cada paso el nodo más cercano recorriendo todo el array D: O(n^2)
void dijkstra(const Grafo& G, int s, vector<double>& D, vector<int>& P);

// Igual, pero saca el nodo más cercano de un montículo: O((n + m) log n)
void dijkstraMonticulo(const Grafo& G, int s, vector<double>& D, vector<int>& P);

// Nodos del camino de s a t a partir de P (vacío si no se puede llegar)
vector<int> recuperarCamino(const vector<int>& P, int t);

#endif
