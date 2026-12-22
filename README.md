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

Como OpenStreetMap cambia con el tiempo, los datos usados están incluidos en el repositorio para obtener siempre los mismos resultados. No hace falta descargarlos para usar el programa. Para volver a hacerlo hay que instalar las librerías de Python (hace falta Python 3.12 o superior):

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
make descargar
```

En Windows (PowerShell), con el entorno activado:

```powershell
py -m venv .venv
.venv\Scripts\activate
python -m pip install -r requirements.txt
python scripts/descargar_datos.py
```

## Compilar y probar

Hace falta `g++` y `make`:

```bash
make          # compila quedamos, las pruebas y los experimentos
./pruebas     # ejecuta las pruebas
make clean    # borra lo compilado
```

Funciona igual en Linux y en Windows. En Windows los programas se llaman `quedamos.exe`, `pruebas.exe` y `experimentos.exe`, y se ejecutan con `.\quedamos.exe`. Se puede compilar en los dos sistemas en la misma carpeta sin que se mezclen los ficheros.

En Windows hace falta MinGW (por ejemplo con MSYS2). Si `make` no existe, se usa `mingw32-make`. Si las tildes salen mal en la consola, se arregla ejecutando antes `chcp 65001`.

## Uso

```bash
./quedamos lat1 lon1 modo1 lat2 lon2 modo2 ... [--tipo TIPOS] [--mapa]
```

- Cada amigo se indica con tres datos: `lat lon modo`, donde `modo` es `pie` o `coche`. Hacen falta al menos dos amigos, y cada uno puede moverse de una forma distinta.
- `--tipo` limita los sitios a uno o varios tipos separados por comas: `bar`, `cafe`, `pub`, `square` (plaza), `bus_stop` o `tram_stop`. Por defecto se usan todos. Los sitios sin nombre no se tienen en cuenta.
- `--mapa` guarda en `mapa.html` dos mapas, uno al lado del otro: a la izquierda el sitio del criterio justo y a la derecha el del eficiente (si los dos eligen el mismo sitio sale un solo mapa). Cada mapa muestra el punto de salida de cada amigo con lo que tarda, el sitio elegido, la ruta de cada amigo en un color y, como puntos blancos, las otras dos mejores opciones. Las calles de los grafos se dibujan en blanco sobre una foto de satélite, así que todo lo que se ve sale de los datos usados. Se abre con cualquier navegador (hace falta conexión a Internet para ver la foto de fondo).

Ejemplo con tres amigos, dos andando y uno en coche, que quieren quedar en un bar, una cafetería o un pub:

```bash
./quedamos 37.9915 -1.1310 pie 37.9757 -1.1294 coche 37.9930 -1.1180 pie --tipo bar,cafe,pub --mapa
```

El programa busca el cruce más cercano a cada amigo en el grafo de su modo, ejecuta Dijkstra desde cada uno y muestra el sitio elegido con cada criterio, lo que tarda cada amigo, el tiempo del que más tarda y la suma de los tiempos. Debajo salen las otras dos mejores opciones con ese criterio, por si el primer sitio no convence. Al final compara los dos criterios: cuántos minutos se ahorra el que más tarda con el criterio justo y cuántos minutos más cuesta entre todos.

## Versión web

También se puede usar desde el navegador, eligiendo a los amigos con clics en el mapa:

```bash
make            # hace falta tener compilado quedamos
make web        # o: python3 scripts/servidor.py (en Windows: py scripts/servidor.py)
```

y se abre `http://localhost:8000`. Cada clic dentro del recuadro (la zona descargada) añade un amigo; en la lista de la izquierda se elige si va a pie o en coche y se puede quitar. Con "Buscar sitio" el servidor ejecuta `./quedamos` con esos amigos y los tipos marcados, y la página enseña la salida del programa y el mapa del resultado. El servidor solo usa la librería estándar de Python y solo acepta conexiones desde el propio ordenador.

## Experimentos

```bash
./experimentos                 # unos 35 segundos
python scripts/graficas.py     # gráficas a partir de los CSV
```

Para las gráficas hay que tener activado el entorno de Python con las librerías instaladas (ver el apartado Datos).

Los resultados se guardan en `resultados/` (un CSV y una gráfica por experimento, y la salida por pantalla en `salida.txt`). Los grupos de amigos se generan al azar con una semilla fija, así que cada ejecución da los mismos grupos. Cada amigo sale de un punto al azar a menos de unos 2 km de la Catedral.

1. **Dijkstra normal y con montículo** (`dijkstra.csv`): se recortan los dos mapas con círculos de 500 m a 5 km alrededor de la Catedral y se mide lo que tarda cada versión desde el centro. Con el mapa a pie entero (32.269 nodos) la versión normal tarda unos 1.950 ms y la del montículo unos 3 ms. Al multiplicar los nodos por 13, la normal tarda unas 190 veces más (crece como n²) y la del montículo unas 18 veces más.
2. **Criterio justo y eficiente** (`criterios.csv`): 100 grupos de 2, 3, 5 y 8 amigos a pie. Los dos criterios casi nunca eligen el mismo sitio (entre el 1 % y el 13 % de los grupos). De media, con el criterio justo el que más tarda llega entre 6 y 8 minutos antes, y a cambio la suma de todos sube entre 0,6 y 12 minutos.
3. **A pie, en coche y mixto** (`modos.csv`): los mismos 100 grupos de 3 amigos yendo todos a pie, todos en coche, o el segundo en coche y los otros a pie. En coche los tiempos bajan mucho (el que más tarda, unos 3 minutos frente a 21 a pie), porque no se cuenta ni el tráfico ni el tiempo de aparcar.

## Estructura

- `src/grafo.h`, `src/grafo.cpp`: clase `Grafo` (listas de adyacencia y lectura del fichero).
- `src/dijkstra.h`, `src/dijkstra.cpp`: las dos versiones de Dijkstra y la reconstrucción del camino.
- `src/quedamos.h`, `src/quedamos.cpp`: lectura de los sitios, cruce más cercano a unas coordenadas y elección del sitio según cada criterio.
- `src/mapa.h`, `src/mapa.cpp`: escritura del mapa en HTML con Leaflet.
- `src/main.cpp`: programa `quedamos`.
- `src/experimentos.cpp`: programa `experimentos`.
- `tests/pruebas.cpp`: pruebas con un grafo pequeño de 7 nodos y con los mapas de Murcia.
- `scripts/descargar_datos.py`: descarga de los datos de OpenStreetMap.
- `scripts/graficas.py`: gráficas de los experimentos.
- `scripts/servidor.py`, `web/index.html`: versión web.
- `resultados/`: resultados de los experimentos.
