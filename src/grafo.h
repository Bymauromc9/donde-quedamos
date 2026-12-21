#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <utility>
#include <vector>
using namespace std;

// Grafo dirigido con listas de adyacencia. Los nodos van de 1 a n
class Grafo
{
private:
    int n;                                 // número de nodos
    int m;                                 // número de aristas
    vector<vector<pair<int, double>>> A;   // A[i]: aristas que salen de i, como pares (destino, tiempo)
    vector<long long> id;                  // identificador de OpenStreetMap de cada nodo
    vector<double> lat;                    // latitud de cada nodo
    vector<double> lon;                    // longitud de cada nodo

    void crear(int nodos);

public:
    Grafo();
    Grafo(int nodos);

    bool leer(const string& fichero);
    void insertarArista(int origen, int destino, double tiempo);

    const vector<pair<int, double>>& adyacentes(int v) const { return A[v]; }
    int numNodos() const { return n; }
    int numAristas() const { return m; }
    double latitud(int v) const { return lat[v]; }
    double longitud(int v) const { return lon[v]; }
};
#endif
