#include "quedamos.h"
#include "dijkstra.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

double distanciaMetros(double lat1, double lon1, double lat2, double lon2) {
    const double RADIO_TIERRA = 6371000.0;
    const double GRADOS_A_RADIANES = 3.14159265358979323846 / 180.0;
    double dLat = (lat2 - lat1) * GRADOS_A_RADIANES;
    double dLon = (lon2 - lon1) * GRADOS_A_RADIANES;
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * GRADOS_A_RADIANES) * cos(lat2 * GRADOS_A_RADIANES) *
               sin(dLon / 2) * sin(dLon / 2);
    return 2 * RADIO_TIERRA * asin(sqrt(a));
}

// Se recorren todos los cruces y se queda con el de menor distancia
int nodoMasCercano(const Grafo& G, double lat, double lon) {
    int mejor = 1;
    double mejorDistancia = INFINITO;
    for (int v = 1; v <= G.numNodos(); v++) {
        double d = distanciaMetros(lat, lon, G.latitud(v), G.longitud(v));
        if (d < mejorDistancia) {
            mejorDistancia = d;
            mejor = v;
        }
    }
    return mejor;
}

// Indica si tipo está en la lista tipos (por ejemplo "bar,cafe").
// Se lee la lista trozo a trozo, cortando en cada coma
static bool tipoElegido(const string& tipo, const string& tipos) {
    if (tipos == "todos") {
        return true;
    }
    stringstream lista(tipos);
    string trozo;
    while (getline(lista, trozo, ',')) {
        if (trozo == tipo) {
            return true;
        }
    }
    return false;
}

// Formato del fichero:
//   k
//   lat lon tipo nombre   (k líneas, entre el tipo y el nombre hay un tabulador)
bool leerSitios(const string& fichero, const string& tipos,
                const vector<Grafo>& grafos, vector<Sitio>& sitios) {
    ifstream f(fichero);
    if (!f) {
        cerr << "No se puede abrir " << fichero << endl;
        return false;
    }
    int k;
    f >> k;
    for (int i = 0; i < k; i++) {
        Sitio sitio;
        f >> sitio.lat >> sitio.lon >> sitio.tipo;
        getline(f, sitio.nombre);
        if (!sitio.nombre.empty() && sitio.nombre[0] == '\t') {
            sitio.nombre.erase(0, 1);
        }
        if (!sitio.nombre.empty() && tipoElegido(sitio.tipo, tipos)) {
            for (int m = 0; m < NUM_MODOS; m++) {
                sitio.nodo[m] = -1;
                if (grafos[m].numNodos() > 0) {
                    sitio.nodo[m] = nodoMasCercano(grafos[m], sitio.lat, sitio.lon);
                }
            }
            sitios.push_back(sitio);
        }
    }
    if (f.fail()) {
        cerr << "Formato incorrecto en " << fichero << endl;
        return false;
    }
    return true;
}

void tiemposSitio(const Sitio& sitio, const vector<Amigo>& amigos,
                  const vector<vector<double>>& tiempos,
                  double& maximo, double& suma) {
    maximo = 0;
    suma = 0;
    for (size_t i = 0; i < amigos.size(); i++) {
        double t = tiempos[i][sitio.nodo[amigos[i].modo]];
        if (t > maximo) {
            maximo = t;
        }
        suma += t;
    }
}

int elegirSitio(const vector<Sitio>& sitios, const vector<Amigo>& amigos,
                const vector<vector<double>>& tiempos, bool justo) {
    int mejor = -1;
    double mejorValor = INFINITO;
    for (size_t c = 0; c < sitios.size(); c++) {
        double maximo, suma;
        tiemposSitio(sitios[c], amigos, tiempos, maximo, suma);
        double valor;
        if (justo) {
            valor = maximo;
        }
        else {
            valor = suma;
        }
        if (valor < mejorValor) {
            mejorValor = valor;
            mejor = c;
        }
    }
    return mejor;
}
