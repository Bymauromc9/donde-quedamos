#ifndef QUEDAMOS_H
#define QUEDAMOS_H

#include <string>
#include <vector>
#include "grafo.h"
using namespace std;

// Maneras de moverse se utiliza en el vector de posicion
const int PIE = 0;
const int COCHE = 1;
const int NUM_MODOS = 2;
const string NOMBRE_MODO[NUM_MODOS] = {"pie", "coche"};

// Ficheros de datos: un grafo por cada modo y los sitios
const string FICHERO_GRAFO[NUM_MODOS] = {"data/murcia_pie.graph",
                                         "data/murcia_coche.graph"};
const string FICHERO_SITIOS = "data/murcia_candidatos.txt";

struct Amigo {
    double lat;
    double lon;
    int modo;         // PIE o COCHE
};

// Sitio donde podria ser el punto de encuentro
struct Sitio {
    double lat;
    double lon;
    string tipo;      // bar, cafe, pub, square, bus_stop o tram_stop
    string nombre;
    int nodo[NUM_MODOS];   // cruce más cercano en cada grafo (-1 si no se ha cargado)
};

// Otro sitio bueno con el mismo criterio, con sus tiempos en minutos
struct Opcion {
    Sitio sitio;
    double maximo;
    double suma;
};

// Sitio elegido con un criterio, la ruta de cada amigo hasta él y lo que tarda
struct Plan {
    string criterio;                // "justo" o "eficiente"
    Sitio sitio;
    vector<vector<int>> rutas;      // rutas[i]: cruces por los que pasa el amigo i
    vector<double> minutos;         // minutos[i]: lo que tarda el amigo i
    double maximo;                  // minutos del amigo que más tarda
    double suma;                    // suma de los minutos de todos
    vector<Opcion> otras;           // siguientes mejores sitios, de mejor a peor
};

// Distancia en metros entre dos puntos de la Tierra (fórmula del haversine)
double distanciaMetros(double lat1, double lon1, double lat2, double lon2);

// Cruce del grafo más cercano a unas coordenadas
int nodoMasCercano(const Grafo& G, double lat, double lon);

// Lee los sitios del fichero. tipos es "todos" o una lista separada por comas
// (por ejemplo "bar,cafe"). Los sitios sin nombre no se guardan.
// Solo se busca el cruce más cercano en los grafos cargados
bool leerSitios(const string& fichero, const string& tipos,
                const vector<Grafo>& grafos, vector<Sitio>& sitios);

// Ejecuta Dijkstra desde el cruce más cercano a cada amigo, en el grafo de su
// modo. tiempos[i] y padres[i] son los vectores D y P del amigo i
void calcularTiempos(const vector<Grafo>& grafos, const vector<Amigo>& amigos,
                     vector<vector<double>>& tiempos, vector<vector<int>>& padres);

// Tiempo del amigo que más tarda y suma de los tiempos para ir a un sitio.
void tiemposSitio(const Sitio& sitio, const vector<Amigo>& amigos,
                  const vector<vector<double>>& tiempos,
                  double& maximo, double& suma);

// Devuelve la posición del mejor sitio:
//justo = true:  el sitio donde el amigo que más tarda, tarda menos
//justo = false: el sitio con menor suma de tiempos
int elegirSitio(const vector<Sitio>& sitios, const vector<Amigo>& amigos,
                const vector<vector<double>>& tiempos, bool justo);

// Posiciones de los cantidad mejores sitios con un criterio, de mejor a peor
vector<int> mejoresSitios(const vector<Sitio>& sitios, const vector<Amigo>& amigos,
                          const vector<vector<double>>& tiempos, bool justo,
                          int cantidad);

#endif
