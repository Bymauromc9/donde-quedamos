#include "grafo.h"
#include <fstream>
#include <iostream>
#include <unordered_map>

Grafo::Grafo() {
    crear(0);
}

Grafo::Grafo(int nodos) {
    crear(nodos);
}

// Deja el grafo con los nodos 1..nodos y sin aristas (la posición 0 no se usa)
void Grafo::crear(int nodos) {
    n = nodos;
    m = 0;
    A.assign(n + 1, vector<pair<int, double>>());
    id.assign(n + 1, 0);
    lat.assign(n + 1, 0.0);
    lon.assign(n + 1, 0.0);
}

// Formato del fichero:
//   n
//   id lat lon                          (n líneas)
//   m
//   origen destino tiempo metros calle  (m líneas)
// Los id de OpenStreetMap se cambian por los números 1..n en el orden en que
// aparecen los nodos
bool Grafo::leer(const string& fichero) {
    ifstream f(fichero);
    if (!f) {
        cerr << "No se puede abrir " << fichero << endl;
        return false;
    }

    int nodos;
    f >> nodos;
    crear(nodos);
    unordered_map<long long, int> numero;   // id de OpenStreetMap -> número de nodo
    for (int i = 1; i <= n; i++) {
        f >> id[i] >> lat[i] >> lon[i];
        numero[id[i]] = i;
    }

    int aristas;
    f >> aristas;
    for (int k = 0; k < aristas; k++) {
        long long origen, destino;
        double tiempo, metros;
        string calle;
        f >> origen >> destino >> tiempo >> metros;
        getline(f, calle);                  // el nombre de la calle no se usa
        if (tiempo < 0) {
            cerr << "Hay una arista con tiempo negativo en " << fichero << endl;
            return false;
        }
        insertarArista(numero[origen], numero[destino], tiempo);
    }

    if (f.fail()) {
        cerr << "Formato incorrecto en " << fichero << endl;
        return false;
    }
    return true;
}

void Grafo::insertarArista(int origen, int destino, double tiempo) {
    A[origen].push_back(make_pair(destino, tiempo));
    m++;
}
