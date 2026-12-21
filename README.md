# ¿Dónde quedamos?

Proyecto de la asignatura **Algoritmos y Estructuras de Datos I** (Tema 4: Grafos), Universidad de Murcia.

Cada amigo indica desde dónde sale (coordenadas) y cómo se mueve (andando o en coche), y el programa propone el punto de encuentro más justo en Murcia (un bar, una plaza o una parada), mostrando el tiempo de cada amigo y su ruta en un mapa.

Se comparan dos criterios:

- **Justo:** minimizar el tiempo del amigo que más tarda.
- **Eficiente:** minimizar la suma de los tiempos.

Los algoritmos de grafos están implementados en C++ por mí, con el algoritmo de Dijkstra. Python se usa solo para descargar y preprocesar los datos, visualizar los resultados y analizarlos.

## Cómo funciona

El mapa de Murcia es un grafo dirigido: cada nodo es un cruce de calles y cada arista es un tramo de calle, con el tiempo que se tarda en recorrerlo (en segundos) como peso. El grafo se guarda con listas de adyacencia.

Para cada amigo se ejecuta Dijkstra desde su punto de salida, lo que da su tiempo hasta todos los cruces. Con esos tiempos se elige, entre todos los candidatos, el que mejor cumple el criterio pedido.

Dijkstra está implementado de dos formas que dan los mismos resultados:

- `dijkstra`: en cada paso busca el nodo más cercano recorriendo todo el array de distancias. Coste O(n²).
- `dijkstraMonticulo`: saca el nodo más cercano de un montículo (`priority_queue`). Coste O((n + m) log n).

## Datos

Los datos salen de OpenStreetMap. La zona es un cuadrado de 6 km de lado centrado en la Catedral de Murcia, que cubre el casco urbano.

| Fichero | Contenido |
|---|---|
| `data/murcia_pie.graph` | Red de calles para ir andando (a 5 km/h) |
| `data/murcia_coche.graph` | Red de calles para ir en coche (a la velocidad máxima de cada vía) |
| `data/murcia_candidatos.txt` | Puntos de encuentro: bares, cafeterías, pubs, plazas y paradas de autobús y tranvía |
| `data/descarga.txt` | Fecha de la descarga y parámetros usados |
| `data/ejemplo_dijkstra.graph` | Grafo pequeño de 7 nodos para las pruebas |

En cada red solo se guarda la parte en la que se puede ir de cualquier cruce a cualquier otro, para que ningún amigo ni ningún sitio se quede aislado.

Formato de los `.graph`:

```
n
id latitud longitud                  (n líneas, una por cruce)
m
origen destino tiempo metros calle   (m líneas, una por tramo)
```

Formato de `murcia_candidatos.txt`:

```
k
latitud longitud tipo nombre         (k líneas, una por sitio)
```

Como OpenStreetMap cambia con el tiempo, los datos usados están incluidos en el repositorio para obtener siempre los mismos resultados. Para volver a descargarlos:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
make descargar
```

## Compilar y probar

Hace falta `g++` y `make`:

```bash
make          # compila las pruebas
./pruebas     # ejecuta las pruebas
make clean    # borra lo compilado
```

## Estructura

- `src/grafo.h`, `src/grafo.cpp`: clase `Grafo` (listas de adyacencia y lectura del fichero).
- `src/dijkstra.h`, `src/dijkstra.cpp`: las dos versiones de Dijkstra y la reconstrucción del camino.
- `tests/pruebas.cpp`: pruebas con el grafo de ejemplo y con los mapas de Murcia.
- `scripts/descargar_datos.py`: descarga de los datos de OpenStreetMap.
