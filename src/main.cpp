#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "grafo.h"
#include "dijkstra.h"
#include "quedamos.h"
#include "mapa.h"
using namespace std;

const string FICHERO_MAPA = "mapa.html";
const int NUM_OPCIONES = 3;   // sitios que se muestran con cada criterio

void mostrarUso() {
    cout << "Uso: ./quedamos lat1 lon1 modo1 lat2 lon2 modo2 ... "
            "[--tipo bar,cafe,pub,square,bus_stop,tram_stop] [--mapa]" << endl;
    cout << "  modo: pie o coche (cómo se mueve cada amigo)" << endl;
    cout << "Ejemplo: ./quedamos 37.9915 -1.1310 pie 37.9757 -1.1294 coche "
            "--tipo bar,cafe --mapa" << endl;
}

// Convierte "pie" o "coche" en PIE o COCHE (-1 si no es ninguno)
int leerModo(const string& texto) {
    for (int m = 0; m < NUM_MODOS; m++) {
        if (texto == NOMBRE_MODO[m]) {
            return m;
        }
    }
    return -1;
}

// Muestra el sitio elegido con un criterio y lo que tarda cada amigo
void mostrarPlan(const string& titulo, const Plan& plan, const vector<Amigo>& amigos) {
    cout << titulo << endl;
    cout << "  Sitio: " << plan.sitio.nombre << " (" << plan.sitio.tipo << ")  "
         << setprecision(5) << plan.sitio.lat << ", " << plan.sitio.lon
         << setprecision(1) << endl;
    for (size_t i = 0; i < amigos.size(); i++) {
        cout << "  Amigo " << i + 1 << " (" << NOMBRE_MODO[amigos[i].modo] << "): "
             << plan.minutos[i] << " min" << endl;
    }
    cout << "  El que más tarda: " << plan.maximo << " min. Suma: " << plan.suma
         << " min" << endl;
    if (!plan.otras.empty()) {
        cout << "  Otras opciones:" << endl;
        for (size_t k = 0; k < plan.otras.size(); k++) {
            const Opcion& opcion = plan.otras[k];
            cout << "    " << k + 2 << ". " << opcion.sitio.nombre << " ("
                 << opcion.sitio.tipo << "): el que más tarda " << opcion.maximo
                 << " min. Suma: " << opcion.suma << " min" << endl;
        }
    }
    cout << endl;
}

int main(int argc, char* argv[]) {
    // Lectura de los argumentos: grupos de tres (lat lon modo) y las opciones
    vector<Amigo> amigos;
    string tipos = "todos";
    bool mapa = false;
    int i = 1;
    while (i < argc) {
        string arg = argv[i];
        if (arg == "--tipo" && i + 1 < argc) {
            tipos = argv[i + 1];
            i += 2;
        }
        else if (arg == "--mapa") {
            mapa = true;
            i++;
        }
        else if (i + 2 < argc && leerModo(argv[i + 2]) != -1) {
            Amigo amigo;
            amigo.lat = atof(argv[i]);
            amigo.lon = atof(argv[i + 1]);
            amigo.modo = leerModo(argv[i + 2]);
            amigos.push_back(amigo);
            i += 3;
        }
        else {
            mostrarUso();
            return 1;
        }
    }
    if (amigos.size() < 2) {
        mostrarUso();
        return 1;
    }

    // Solo se cargan los grafos de los modos que usa algún amigo
    vector<Grafo> grafos(NUM_MODOS);
    for (size_t a = 0; a < amigos.size(); a++) {
        int m = amigos[a].modo;
        if (grafos[m].numNodos() == 0 && !grafos[m].leer(FICHERO_GRAFO[m])) {
            return 1;
        }
    }
    vector<Sitio> sitios;
    if (!leerSitios(FICHERO_SITIOS, tipos, grafos, sitios)) {
        return 1;
    }
    if (sitios.empty()) {
        cerr << "No hay sitios de tipo " << tipos << endl;
        return 1;
    }

    // Dijkstra desde el cruce más cercano a cada amigo, en el grafo de su modo
    int numAmigos = amigos.size();
    vector<vector<double>> tiempos;
    vector<vector<int>> padres;
    calcularTiempos(grafos, amigos, tiempos, padres);

    // Sitio elegido con cada criterio, con la ruta y los minutos de cada amigo,
    // y los siguientes mejores sitios
    vector<Plan> planes(2);
    planes[0].criterio = "justo";
    planes[1].criterio = "eficiente";
    for (int p = 0; p < 2; p++) {
        vector<int> mejores = mejoresSitios(sitios, amigos, tiempos, p == 0, NUM_OPCIONES);
        planes[p].sitio = sitios[mejores[0]];
        for (int a = 0; a < numAmigos; a++) {
            int nodo = planes[p].sitio.nodo[amigos[a].modo];
            planes[p].rutas.push_back(recuperarCamino(padres[a], nodo));
            planes[p].minutos.push_back(tiempos[a][nodo] / 60);
        }
        double maximo, suma;
        tiemposSitio(planes[p].sitio, amigos, tiempos, maximo, suma);
        planes[p].maximo = maximo / 60;
        planes[p].suma = suma / 60;

        for (size_t k = 1; k < mejores.size(); k++) {
            Opcion opcion;
            opcion.sitio = sitios[mejores[k]];
            tiemposSitio(opcion.sitio, amigos, tiempos, maximo, suma);
            opcion.maximo = maximo / 60;
            opcion.suma = suma / 60;
            planes[p].otras.push_back(opcion);
        }
    }

    cout << fixed << setprecision(1);
    cout << numAmigos << " amigos, " << sitios.size() << " sitios de tipo "
         << tipos << endl << endl;
    mostrarPlan("Criterio justo (que el que más tarda, tarde lo menos posible):",
                planes[0], amigos);
    mostrarPlan("Criterio eficiente (que la suma de los tiempos sea la menor):",
                planes[1], amigos);

    // Comparación de los dos criterios
    if (planes[0].sitio.lat == planes[1].sitio.lat &&
        planes[0].sitio.lon == planes[1].sitio.lon) {
        cout << "Los dos criterios eligen el mismo sitio." << endl;
        planes[0].criterio = "justo y eficiente";
        planes.pop_back();       // en el mapa se dibuja una sola vez
    }
    else {
        cout << "Con el criterio justo, el que más tarda llega "
             << planes[1].maximo - planes[0].maximo << " min antes, a cambio de "
             << planes[0].suma - planes[1].suma << " min más entre todos." << endl;
    }

    if (mapa) {
        if (!escribirMapa(FICHERO_MAPA, grafos, amigos, planes)) {
            return 1;
        }
        cout << endl << "Mapa guardado en " << FICHERO_MAPA << endl;
    }
    return 0;
}
