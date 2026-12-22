#ifndef MAPA_H
#define MAPA_H

#include <string>
#include <vector>
#include "grafo.h"
#include "quedamos.h"
using namespace std;

// Escribe una página HTML con un mapa por cada plan, uno al lado del otro.
// Cada mapa dibuja las calles, a los amigos, el sitio elegido y la ruta de
// cada amigo
bool escribirMapa(const string& fichero, const vector<Grafo>& grafos,
                  const vector<Amigo>& amigos, const vector<Plan>& planes);

#endif
