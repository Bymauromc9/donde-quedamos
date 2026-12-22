# ¿Dónde quedamos?

Proyecto de la asignatura **Algoritmos y Estructuras de Datos I** (Tema 4: Grafos), Universidad de Murcia.

Cada amigo indica desde dónde sale (coordenadas) y cómo se mueve (andando o en coche), y el programa propone el punto de encuentro más justo en Murcia (un bar, una plaza o una parada), mostrando el tiempo de cada amigo y su ruta en un mapa.

Se comparan dos criterios:

- **Justo:** minimizar el tiempo del amigo que más tarda.
- **Eficiente:** minimizar la suma de los tiempos.

Los algoritmos de grafos están implementados en C++ por mí, con el algoritmo de Dijkstra. Python se usa solo para descargar y preprocesar los datos, visualizar los resultados y analizarlos.

## Cómo funciona

El mapa de Murcia es un grafo dirigido: cada nodo es un cruce de calles y cada arista es un tramo de calle, con el tiempo que se tarda en recorrerlo (en segundos) como peso. El grafo se guarda con listas de adyacencia.

Para cada amigo se ejecuta Dijkstra desde su punto de salida, lo que da su tiempo hasta todos los cruces. Cada amigo usa el grafo de su forma de moverse (a pie o en coche). Con esos tiempos se elige, entre todos los candidatos, el mejor sitio con cada uno de los dos criterios.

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
make          # compila quedamos y las pruebas
./pruebas     # ejecuta las pruebas
make clean    # borra lo compilado
```

## Uso

```bash
./quedamos lat1 lon1 modo1 lat2 lon2 modo2 ... [--tipo TIPOS] [--mapa]
```

- Cada amigo se indica con tres datos: `lat lon modo`, donde `modo` es `pie` o `coche`. Hacen falta al menos dos amigos, y cada uno puede moverse de una forma distinta.
- `--tipo` limita los sitios a uno o varios tipos separados por comas: `bar`, `cafe`, `pub`, `square` (plaza), `bus_stop` o `tram_stop`. Por defecto se usan todos. Los sitios sin nombre no se tienen en cuenta.
- `--mapa` guarda en `mapa.html` dos mapas, uno al lado del otro: a la izquierda el sitio del criterio justo y a la derecha el del eficiente (si los dos eligen el mismo sitio sale un solo mapa). Cada mapa muestra el punto de salida de cada amigo con lo que tarda, el sitio elegido y la ruta de cada amigo en un color. Las calles de los grafos se dibujan en blanco sobre una foto de satélite, así que todo lo que se ve sale de los datos usados. Se abre con cualquier navegador (hace falta conexión a Internet para ver la foto de fondo).

Ejemplo con tres amigos, dos andando y uno en coche, que quieren quedar en un bar, una cafetería o un pub:

```bash
./quedamos 37.9915 -1.1310 pie 37.9757 -1.1294 coche 37.9930 -1.1180 pie --tipo bar,cafe,pub --mapa
```

El programa busca el cruce más cercano a cada amigo en el grafo de su modo, ejecuta Dijkstra desde cada uno y muestra el sitio elegido con cada criterio, lo que tarda cada amigo, el tiempo del que más tarda y la suma de los tiempos. Al final compara los dos criterios: cuántos minutos se ahorra el que más tarda con el criterio justo y cuántos minutos más cuesta entre todos.

## Estructura

- `src/grafo.h`, `src/grafo.cpp`: clase `Grafo` (listas de adyacencia y lectura del fichero).
- `src/dijkstra.h`, `src/dijkstra.cpp`: las dos versiones de Dijkstra y la reconstrucción del camino.
- `src/quedamos.h`, `src/quedamos.cpp`: lectura de los sitios, cruce más cercano a unas coordenadas y elección del sitio según cada criterio.
- `src/mapa.h`, `src/mapa.cpp`: escritura del mapa en HTML con Leaflet.
- `src/main.cpp`: programa `quedamos`.
- `tests/pruebas.cpp`: pruebas con un grafo pequeño de 7 nodos y con los mapas de Murcia.
- `scripts/descargar_datos.py`: descarga de los datos de OpenStreetMap.
