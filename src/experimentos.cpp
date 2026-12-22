#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "grafo.h"
#include "dijkstra.h"
#include "quedamos.h"
using namespace std;

// Centro de la zona descargada (Catedral de Murcia)
const double CENTRO_LAT = 37.98390;
const double CENTRO_LON = -1.12860;

const int SEMILLA = 2026;      // misma semilla, mismos grupos en cada ejecución
const int NUM_GRUPOS = 100;    // grupos de amigos por cada caso

// Número al azar entre minimo y maximo
double aleatorio(double minimo, double maximo) {
    return minimo + (maximo - minimo) * rand() / RAND_MAX;
}

// Grupo de amigos que salen de puntos al azar a menos de unos 2 km del centro
// en cada dirección. Todos van a pie
vector<Amigo> grupoAleatorio(int numAmigos) {
    const double DOS_KM_LAT = 0.018;
    const double DOS_KM_LON = 0.0228;
    vector<Amigo> amigos(numAmigos);
    for (int i = 0; i < numAmigos; i++) {
        amigos[i].lat = aleatorio(CENTRO_LAT - DOS_KM_LAT, CENTRO_LAT + DOS_KM_LAT);
        amigos[i].lon = aleatorio(CENTRO_LON - DOS_KM_LON, CENTRO_LON + DOS_KM_LON);
        amigos[i].modo = PIE;
    }
    return amigos;
}

// Grafo con los nodos de G que están a menos de radio metros del centro y las
// aristas entre ellos. Los nodos se vuelven a numerar de 1 a n.
// origen pasa a ser el número del nodo en el grafo nuevo
Grafo recortar(const Grafo& G, double radio, int& origen) {
    vector<int> nuevo(G.numNodos() + 1, 0);   // 0 si el nodo no entra
    int nodos = 0;
    for (int v = 1; v <= G.numNodos(); v++) {
        if (distanciaMetros(CENTRO_LAT, CENTRO_LON, G.latitud(v), G.longitud(v)) <= radio) {
            nodos++;
            nuevo[v] = nodos;
        }
    }
    Grafo R(nodos);
    for (int v = 1; v <= G.numNodos(); v++) {
        if (nuevo[v] != 0) {
            const vector<pair<int, double>>& vecinos = G.adyacentes(v);
            for (size_t k = 0; k < vecinos.size(); k++) {
                int w = vecinos[k].first;
                if (nuevo[w] != 0) {
                    R.insertarArista(nuevo[v], nuevo[w], vecinos[k].second);
                }
            }
        }
    }
    origen = nuevo[origen];
    return R;
}

// Milisegundos que tarda de media una versión de Dijkstra desde origen
double medirDijkstra(const Grafo& G, int origen, bool monticulo, int repeticiones) {
    vector<double> D;
    vector<int> P;
    clock_t inicio = clock();
    for (int r = 0; r < repeticiones; r++) {
        if (monticulo) {
            dijkstraMonticulo(G, origen, D, P);
        }
        else {
            dijkstra(G, origen, D, P);
        }
    }
    clock_t fin = clock();
    return 1000.0 * (fin - inicio) / CLOCKS_PER_SEC / repeticiones;
}

// Experimento 1: tiempo de las dos versiones de Dijkstra en grafos de
// distinto tamaño, recortando cada mapa con círculos cada vez más grandes
void experimentoDijkstra(const vector<Grafo>& grafos) {
    ofstream f("resultados/dijkstra.csv");
    f << fixed << setprecision(3);
    f << "grafo,radio_m,nodos,aristas,ms_normal,ms_monticulo" << endl;
    cout << "Experimento 1: Dijkstra normal y con montículo" << endl;

    const int RADIOS[] = {500, 1000, 1500, 2000, 2500, 3000, 5000};
    const int NUM_RADIOS = 7;
    for (int m = 0; m < NUM_MODOS; m++) {
        for (int r = 0; r < NUM_RADIOS; r++) {
            int origen = nodoMasCercano(grafos[m], CENTRO_LAT, CENTRO_LON);
            Grafo R = recortar(grafos[m], RADIOS[r], origen);
            double normal = medirDijkstra(R, origen, false, 3);
            double monticulo = medirDijkstra(R, origen, true, 20);
            f << NOMBRE_MODO[m] << "," << RADIOS[r] << "," << R.numNodos() << ","
              << R.numAristas() << "," << normal << "," << monticulo << endl;
            cout << "  " << NOMBRE_MODO[m] << ", radio " << RADIOS[r] << " m: "
                 << R.numNodos() << " nodos, normal " << normal << " ms, montículo "
                 << setprecision(2) << monticulo << setprecision(1) << " ms" << endl;
        }
    }
}

// Elige el sitio con los dos criterios y devuelve sus tiempos en minutos
void compararCriterios(const vector<Grafo>& grafos, const vector<Sitio>& sitios,
                       const vector<Amigo>& amigos, double& maxJusto, double& sumaJusto,
                       double& maxEficiente, double& sumaEficiente, bool& mismoSitio) {
    vector<vector<double>> tiempos;
    vector<vector<int>> padres;
    calcularTiempos(grafos, amigos, tiempos, padres);
    int justo = elegirSitio(sitios, amigos, tiempos, true);
    int eficiente = elegirSitio(sitios, amigos, tiempos, false);
    tiemposSitio(sitios[justo], amigos, tiempos, maxJusto, sumaJusto);
    tiemposSitio(sitios[eficiente], amigos, tiempos, maxEficiente, sumaEficiente);
    maxJusto /= 60;
    sumaJusto /= 60;
    maxEficiente /= 60;
    sumaEficiente /= 60;
    mismoSitio = justo == eficiente;
}

// Experimento 2: qué se gana y qué se pierde con el criterio justo frente al
// eficiente, según el número de amigos (todos a pie)
void experimentoCriterios(const vector<Grafo>& grafos, const vector<Sitio>& sitios) {
    ofstream f("resultados/criterios.csv");
    f << fixed << setprecision(2);
    f << "amigos,mismo_sitio_pct,max_justo,max_eficiente,suma_justo,suma_eficiente,"
         "ahorro_max_medio,ahorro_max_mayor,coste_suma_medio" << endl;
    cout << endl << "Experimento 2: criterio justo y eficiente (" << NUM_GRUPOS
         << " grupos a pie)" << endl;

    const int TAMANOS[] = {2, 3, 5, 8};
    const int NUM_TAMANOS = 4;
    for (int t = 0; t < NUM_TAMANOS; t++) {
        int mismos = 0;
        double totalMaxJusto = 0, totalMaxEficiente = 0;
        double totalSumaJusto = 0, totalSumaEficiente = 0;
        double ahorroMayor = 0;
        for (int g = 0; g < NUM_GRUPOS; g++) {
            vector<Amigo> amigos = grupoAleatorio(TAMANOS[t]);
            double maxJusto, sumaJusto, maxEficiente, sumaEficiente;
            bool mismoSitio;
            compararCriterios(grafos, sitios, amigos, maxJusto, sumaJusto,
                              maxEficiente, sumaEficiente, mismoSitio);
            if (mismoSitio) {
                mismos++;
            }
            totalMaxJusto += maxJusto;
            totalMaxEficiente += maxEficiente;
            totalSumaJusto += sumaJusto;
            totalSumaEficiente += sumaEficiente;
            if (maxEficiente - maxJusto > ahorroMayor) {
                ahorroMayor = maxEficiente - maxJusto;
            }
        }
        double porcentaje = 100.0 * mismos / NUM_GRUPOS;
        double maxJusto = totalMaxJusto / NUM_GRUPOS;
        double maxEficiente = totalMaxEficiente / NUM_GRUPOS;
        double sumaJusto = totalSumaJusto / NUM_GRUPOS;
        double sumaEficiente = totalSumaEficiente / NUM_GRUPOS;
        f << TAMANOS[t] << "," << porcentaje << "," << maxJusto << "," << maxEficiente
          << "," << sumaJusto << "," << sumaEficiente << "," << maxEficiente - maxJusto
          << "," << ahorroMayor << "," << sumaJusto - sumaEficiente << endl;
        cout << "  " << TAMANOS[t] << " amigos: mismo sitio en el " << porcentaje
             << "% de los grupos. El que más tarda: " << maxJusto << " min (justo) y "
             << maxEficiente << " min (eficiente). Suma: " << sumaJusto
             << " min (justo) y " << sumaEficiente << " min (eficiente)" << endl;
    }
}

// Experimento 3: los mismos grupos de 3 amigos yendo todos a pie, todos en
// coche, o mezclados (el segundo amigo en coche y los otros a pie)
void experimentoModos(const vector<Grafo>& grafos, const vector<Sitio>& sitios) {
    ofstream f("resultados/modos.csv");
    f << fixed << setprecision(2);
    f << "modo,mismo_sitio_pct,max_justo,max_eficiente,suma_justo,suma_eficiente" << endl;
    cout << endl << "Experimento 3: a pie, en coche y mixto (" << NUM_GRUPOS
         << " grupos de 3 amigos)" << endl;

    vector<vector<Amigo>> grupos;
    for (int g = 0; g < NUM_GRUPOS; g++) {
        grupos.push_back(grupoAleatorio(3));
    }

    const string CASOS[] = {"pie", "coche", "mixto"};
    for (int c = 0; c < 3; c++) {
        int mismos = 0;
        double totalMaxJusto = 0, totalMaxEficiente = 0;
        double totalSumaJusto = 0, totalSumaEficiente = 0;
        for (int g = 0; g < NUM_GRUPOS; g++) {
            vector<Amigo> amigos = grupos[g];
            for (size_t i = 0; i < amigos.size(); i++) {
                if (CASOS[c] == "pie") {
                    amigos[i].modo = PIE;
                }
                else if (CASOS[c] == "coche") {
                    amigos[i].modo = COCHE;
                }
                else if (i == 1) {
                    amigos[i].modo = COCHE;
                }
                else {
                    amigos[i].modo = PIE;
                }
            }
            double maxJusto, sumaJusto, maxEficiente, sumaEficiente;
            bool mismoSitio;
            compararCriterios(grafos, sitios, amigos, maxJusto, sumaJusto,
                              maxEficiente, sumaEficiente, mismoSitio);
            if (mismoSitio) {
                mismos++;
            }
            totalMaxJusto += maxJusto;
            totalMaxEficiente += maxEficiente;
            totalSumaJusto += sumaJusto;
            totalSumaEficiente += sumaEficiente;
        }
        double porcentaje = 100.0 * mismos / NUM_GRUPOS;
        f << CASOS[c] << "," << porcentaje << "," << totalMaxJusto / NUM_GRUPOS << ","
          << totalMaxEficiente / NUM_GRUPOS << "," << totalSumaJusto / NUM_GRUPOS << ","
          << totalSumaEficiente / NUM_GRUPOS << endl;
        cout << "  " << CASOS[c] << ": el que más tarda " << totalMaxJusto / NUM_GRUPOS
             << " min (justo). Suma " << totalSumaEficiente / NUM_GRUPOS
             << " min (eficiente). Mismo sitio en el " << porcentaje << "%" << endl;
    }
}

int main() {
    vector<Grafo> grafos(NUM_MODOS);
    for (int m = 0; m < NUM_MODOS; m++) {
        if (!grafos[m].leer(FICHERO_GRAFO[m])) {
            return 1;
        }
    }
    vector<Sitio> sitios;
    if (!leerSitios(FICHERO_SITIOS, "todos", grafos, sitios)) {
        return 1;
    }
    ofstream prueba("resultados/dijkstra.csv");
    if (!prueba) {
        cerr << "No se puede escribir en la carpeta resultados" << endl;
        return 1;
    }
    prueba.close();

    srand(SEMILLA);
    cout << fixed << setprecision(1);
    experimentoDijkstra(grafos);
    experimentoCriterios(grafos, sitios);
    experimentoModos(grafos, sitios);
    cout << endl << "Resultados guardados en la carpeta resultados" << endl;
    return 0;
}
