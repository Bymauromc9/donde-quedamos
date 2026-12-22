#include "mapa.h"
#include <fstream>
#include <iomanip>
#include <iostream>

// Un color distinto para cada amigo (si hay más de 8 se repiten)
const string COLORES[] = {"red", "blue", "lime", "magenta",
                          "orange", "cyan", "yellow", "black"};
const int NUM_COLORES = 8;

// Rectángulo del mapa que se va a dibujar
struct Zona {
    double minLat, maxLat;
    double minLon, maxLon;
};

// Agranda la zona si hace falta para que contenga el punto
static void ampliar(Zona& zona, double lat, double lon) {
    if (lat < zona.minLat) zona.minLat = lat;
    if (lat > zona.maxLat) zona.maxLat = lat;
    if (lon < zona.minLon) zona.minLon = lon;
    if (lon > zona.maxLon) zona.maxLon = lon;
}

static bool dentro(const Zona& zona, double lat, double lon) {
    return lat >= zona.minLat && lat <= zona.maxLat &&
           lon >= zona.minLon && lon <= zona.maxLon;
}

// Indica si existe la arista (v, w)
static bool hayArista(const Grafo& G, int v, int w) {
    const vector<pair<int, double>>& vecinos = G.adyacentes(v);
    for (size_t k = 0; k < vecinos.size(); k++) {
        if (vecinos[k].first == w) {
            return true;
        }
    }
    return false;
}

// Pone una barra delante de las comillas simples para que el nombre del
// sitio no corte el texto en JavaScript
static string escapar(const string& texto) {
    string resultado;
    for (size_t i = 0; i < texto.length(); i++) {
        if (texto[i] == '\'' || texto[i] == '\\') {
            resultado += '\\';
        }
        resultado += texto[i];
    }
    return resultado;
}

// Zona con todos los amigos y todas las rutas, y unos 400 metros de margen
static Zona calcularZona(const vector<Grafo>& grafos, const vector<Amigo>& amigos,
                         const vector<Plan>& planes) {
    Zona zona;
    zona.minLat = zona.maxLat = amigos[0].lat;
    zona.minLon = zona.maxLon = amigos[0].lon;
    for (size_t i = 0; i < amigos.size(); i++) {
        ampliar(zona, amigos[i].lat, amigos[i].lon);
        const Grafo& G = grafos[amigos[i].modo];
        for (size_t p = 0; p < planes.size(); p++) {
            const vector<int>& ruta = planes[p].rutas[i];
            for (size_t k = 0; k < ruta.size(); k++) {
                ampliar(zona, G.latitud(ruta[k]), G.longitud(ruta[k]));
            }
        }
    }
    const double MARGEN = 0.004;
    zona.minLat -= MARGEN;
    zona.maxLat += MARGEN;
    zona.minLon -= MARGEN;
    zona.maxLon += MARGEN;
    return zona;
}

// Principio de la página: estilos y, por cada plan, una columna con el
// título arriba y el hueco del mapa debajo
static void escribirCabecera(ofstream& f, const vector<Plan>& planes) {
    f << "<!DOCTYPE html>\n<html>\n<head>\n<meta charset=\"utf-8\">\n"
      << "<title>¿Dónde quedamos?</title>\n"
      << "<link rel=\"stylesheet\" href=\"https://unpkg.com/leaflet@1.9.4/dist/leaflet.css\">\n"
      << "<script src=\"https://unpkg.com/leaflet@1.9.4/dist/leaflet.js\"></script>\n"
      << "<style>\n"
      << "html, body { height: 100%; margin: 0; font: 14px sans-serif; }\n"
      << "#contenedor { display: flex; height: 100%; }\n"
      << ".panel { flex: 1; display: flex; flex-direction: column; border-left: 3px solid #222; }\n"
      << ".titulo { padding: 8px 12px; background: #222; color: white; }\n"
      << ".mapa { flex: 1; }\n"
      << "</style>\n</head>\n<body>\n<div id=\"contenedor\">\n";

    f << setprecision(1);
    for (size_t p = 0; p < planes.size(); p++) {
        f << "<div class=\"panel\"><div class=\"titulo\"><b>Criterio "
          << planes[p].criterio << "</b>: " << planes[p].sitio.nombre << " ("
          << planes[p].sitio.tipo << ")<br>El que más tarda: " << planes[p].maximo
          << " min. Suma: " << planes[p].suma << " min</div>"
          << "<div class=\"mapa\" id=\"mapa" << p << "\"></div></div>\n";
    }
    f << "</div>\n";
}

// Tramos de calle de los grafos que caen dentro de la zona, para que se vea
// por dónde van las rutas. Si una calle es de doble sentido tiene las aristas
// (v, w) y (w, v): solo se escribe la que sale del nodo menor
static void escribirCalles(ofstream& f, const vector<Grafo>& grafos, const Zona& zona) {
    f << setprecision(6) << "var calles = [";
    for (size_t m = 0; m < grafos.size(); m++) {
        const Grafo& G = grafos[m];
        for (int v = 1; v <= G.numNodos(); v++) {
            if (dentro(zona, G.latitud(v), G.longitud(v))) {
                const vector<pair<int, double>>& vecinos = G.adyacentes(v);
                for (size_t k = 0; k < vecinos.size(); k++) {
                    int w = vecinos[k].first;
                    bool repetida = w < v && hayArista(G, w, v);
                    if (!repetida && dentro(zona, G.latitud(w), G.longitud(w))) {
                        f << "[[" << G.latitud(v) << "," << G.longitud(v) << "],["
                          << G.latitud(w) << "," << G.longitud(w) << "]],";
                    }
                }
            }
        }
    }
    f << "];\n";
}

// Dibuja en el mapa la ruta de cada amigo, su punto de salida con lo que
// tarda, el sitio elegido y las otras opciones
static void escribirPlan(ofstream& f, int p, const vector<Grafo>& grafos,
                         const vector<Amigo>& amigos, const Plan& plan) {
    f << setprecision(6) << "var mapa" << p << " = crearMapa('mapa" << p << "');\n";
    for (size_t i = 0; i < amigos.size(); i++) {
        const Grafo& G = grafos[amigos[i].modo];
        const vector<int>& ruta = plan.rutas[i];
        string color = COLORES[i % NUM_COLORES];

        f << "L.polyline([";
        for (size_t k = 0; k < ruta.size(); k++) {
            f << "[" << G.latitud(ruta[k]) << ", " << G.longitud(ruta[k]) << "], ";
        }
        f << "], {color: '" << color << "', weight: 5}).addTo(mapa" << p << ");\n";

        f << "L.circleMarker([" << amigos[i].lat << ", " << amigos[i].lon
          << "], {color: '" << color << "', radius: 9, fillOpacity: 1}).addTo(mapa"
          << p << ").bindTooltip('Amigo " << i + 1 << " ("
          << NOMBRE_MODO[amigos[i].modo] << "): " << setprecision(1)
          << plan.minutos[i] << setprecision(6) << " min', {permanent: true});\n";
    }
    f << "L.marker([" << plan.sitio.lat << ", " << plan.sitio.lon
      << "]).addTo(mapa" << p << ").bindTooltip('<b>" << escapar(plan.sitio.nombre)
      << "</b> (" << escapar(plan.sitio.tipo)
      << ")', {permanent: true, direction: 'top', offset: [0, -40]});\n";

    // Las otras opciones son puntos blancos; su nombre sale al pasar el ratón
    for (size_t k = 0; k < plan.otras.size(); k++) {
        const Opcion& opcion = plan.otras[k];
        f << "L.circleMarker([" << opcion.sitio.lat << ", " << opcion.sitio.lon
          << "], {color: 'black', fillColor: 'white', radius: 7, fillOpacity: 1})"
          << ".addTo(mapa" << p << ").bindTooltip('" << k + 2 << ". "
          << escapar(opcion.sitio.nombre) << " (" << escapar(opcion.sitio.tipo)
          << "): el que más tarda " << setprecision(1) << opcion.maximo
          << " min. Suma: " << opcion.suma << setprecision(6) << " min');\n";
    }
}

bool escribirMapa(const string& fichero, const vector<Grafo>& grafos,
                  const vector<Amigo>& amigos, const vector<Plan>& planes) {
    ofstream f(fichero);
    if (!f) {
        cerr << "No se puede escribir " << fichero << endl;
        return false;
    }
    f << fixed;
    escribirCabecera(f, planes);

    f << "<script>\n";
    escribirCalles(f, grafos, calcularZona(grafos, amigos, planes));

    // Puntos que tienen que verse al abrir el mapa: amigos y sitios elegidos
    f << "var puntos = [";
    for (size_t i = 0; i < amigos.size(); i++) {
        f << "[" << amigos[i].lat << ", " << amigos[i].lon << "], ";
    }
    for (size_t p = 0; p < planes.size(); p++) {
        f << "[" << planes[p].sitio.lat << ", " << planes[p].sitio.lon << "], ";
    }
    f << "];\n";

    // Crea un mapa con la foto de satélite de fondo y encima las calles en
    // blanco algo transparente, para que no tapen las rutas.
    // preferCanvas hace que dibuje más rápido las miles de líneas de las calles
    f << "function crearMapa(id) {\n"
      << "  var mapa = L.map(id, {preferCanvas: true});\n"
      << "  L.tileLayer('https://server.arcgisonline.com/ArcGIS/rest/services/"
         "World_Imagery/MapServer/tile/{z}/{y}/{x}', "
         "{maxZoom: 19, attribution: 'Imágenes &copy; Esri'}).addTo(mapa);\n"
      << "  L.polyline(calles, {color: 'white', weight: 1.5, opacity: 0.4}).addTo(mapa);\n"
      << "  mapa.fitBounds(puntos, {padding: [40, 40]});\n"
      << "  return mapa;\n"
      << "}\n";

    for (size_t p = 0; p < planes.size(); p++) {
        escribirPlan(f, p, grafos, amigos, planes[p]);
    }
    f << "</script>\n</body>\n</html>\n";
    return true;
}
