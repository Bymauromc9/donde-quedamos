#!/usr/bin/env python3
"""Descarga de OpenStreetMap los datos de Murcia y los escribe en texto plano.

Genera en data/:
  - murcia_pie.graph    red peatonal (tiempo andando a 5 km/h)
  - murcia_coche.graph  red de conducción (tiempo según la velocidad de cada vía)
  - murcia_candidatos.txt  puntos de encuentro candidatos (bares, cafeterías,
                           plazas y paradas de autobús y tranvía)
  - descarga.txt        fecha de la descarga y parámetros, para que se pueda
                        reproducir
"""

from datetime import datetime, timezone
from pathlib import Path

import osmnx as ox

RAIZ = Path(__file__).resolve().parent.parent
DATOS = RAIZ / "data"

# Zona: cuadrado de 2 * DISTANCIA metros de lado centrado en la Catedral de
# Murcia. Cubre el casco urbano de la ciudad.
CENTRO = (37.98390, -1.12860)  # (latitud, longitud)
DISTANCIA = 3000  # metros desde el centro hasta cada borde del cuadrado

VELOCIDAD_PIE_KMH = 5.0  # velocidad media andando

# Etiquetas de OpenStreetMap de los puntos candidatos para quedar
ETIQUETAS_CANDIDATOS = {
    "amenity": ["bar", "cafe", "pub"],
    "place": "square",
    "highway": "bus_stop",
    "railway": "tram_stop",
}


def descargar_red(tipo_red):
    """Descarga la red y se queda con su mayor componente fuertemente conexa.

    Así, desde cualquier nodo se puede llegar a cualquier otro: ningún amigo ni
    ningún candidato se queda aislado.
    """
    G = ox.graph_from_point(CENTRO, dist=DISTANCIA, dist_type="bbox",
                            network_type=tipo_red, simplify=False)
    return ox.truncate.largest_component(G, strongly=True)


def tiempos_pie(G):
    """Tiempo de cada arista andando: longitud / velocidad (en segundos)."""
    metros_por_segundo = VELOCIDAD_PIE_KMH * 1000 / 3600
    for _, _, datos in G.edges(data=True):
        datos["travel_time"] = datos["length"] / metros_por_segundo
    return G


def tiempos_coche(G):
    """Tiempo de cada arista en coche con las funciones de osmnx.

    add_edge_speeds usa el límite de velocidad de OSM (maxspeed) y, si una vía
    no lo tiene, la media de las vías del mismo tipo. add_edge_travel_times
    calcula longitud / velocidad (en segundos).
    """
    G = ox.routing.add_edge_speeds(G)
    return ox.routing.add_edge_travel_times(G)


def limpiar(texto):
    """Quita tabuladores y saltos de línea de un nombre."""
    if isinstance(texto, list):
        texto = ", ".join(str(t) for t in texto)
    if texto is None or texto != texto:  # None o NaN
        return ""
    return str(texto).replace("\t", " ").replace("\n", " ").strip()


def escribir_grafo(G, fichero):
    """Escribe el grafo en el formato de texto que lee la clase Grafo."""
    nodos = sorted(G.nodes(data=True), key=lambda item: int(item[0]))
    aristas = sorted(G.edges(data=True),
                     key=lambda item: (int(item[0]), int(item[1]),
                                       float(item[2]["travel_time"])))
    with fichero.open("w", encoding="utf-8") as f:
        f.write(f"{len(nodos)}\n")
        for id_nodo, datos in nodos:
            f.write(f"{int(id_nodo)} {datos['y']:.7f} {datos['x']:.7f}\n")
        f.write(f"{len(aristas)}\n")
        for origen, destino, datos in aristas:
            f.write(f"{int(origen)} {int(destino)} "
                    f"{float(datos['travel_time']):.3f} "
                    f"{float(datos['length']):.3f}\t"
                    f"{limpiar(datos.get('name'))}\n")
    return len(nodos), len(aristas)


def tipo_candidato(fila):
    """Tipo legible del candidato a partir de sus etiquetas de OSM."""
    for clave in ("amenity", "place", "highway", "railway"):
        valor = fila.get(clave)
        if isinstance(valor, str):
            return valor
    return "otro"


def escribir_candidatos(fichero):
    """Descarga los candidatos y escribe una línea por cada uno.

    Formato:
        k
        latitud longitud tipo\tnombre   (k líneas)
    Las plazas suelen ser polígonos; de ellas se toma un punto interior.
    """
    gdf = ox.features_from_point(CENTRO, tags=ETIQUETAS_CANDIDATOS,
                                 dist=DISTANCIA)
    filas = []
    for _, fila in gdf.iterrows():
        punto = fila.geometry.representative_point()
        filas.append((round(punto.y, 7), round(punto.x, 7),
                      tipo_candidato(fila), limpiar(fila.get("name"))))
    filas.sort()  # orden fijo: el fichero no depende del orden de OSM
    with fichero.open("w", encoding="utf-8") as f:
        f.write(f"{len(filas)}\n")
        for lat, lon, tipo, nombre in filas:
            f.write(f"{lat:.7f} {lon:.7f} {tipo}\t{nombre}\n")
    return len(filas)


def main():
    DATOS.mkdir(exist_ok=True)
    fecha = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    resumen = [
        f"Fecha de descarga: {fecha}",
        f"osmnx {ox.__version__}",
        f"Zona: cuadrado de {2 * DISTANCIA} m de lado centrado en "
        f"{CENTRO[0]}, {CENTRO[1]} (Catedral de Murcia)",
        f"Velocidad a pie: {VELOCIDAD_PIE_KMH} km/h",
    ]

    print("Descargando la red peatonal...")
    n, m = escribir_grafo(tiempos_pie(descargar_red("walk")),
                          DATOS / "murcia_pie.graph")
    resumen.append(f"murcia_pie.graph: {n} nodos, {m} aristas")

    print("Descargando la red de conducción...")
    n, m = escribir_grafo(tiempos_coche(descargar_red("drive")),
                          DATOS / "murcia_coche.graph")
    resumen.append(f"murcia_coche.graph: {n} nodos, {m} aristas")

    print("Descargando los puntos candidatos...")
    k = escribir_candidatos(DATOS / "murcia_candidatos.txt")
    resumen.append(f"murcia_candidatos.txt: {k} candidatos")

    (DATOS / "descarga.txt").write_text("\n".join(resumen) + "\n",
                                        encoding="utf-8")
    print("\n".join(resumen))


if __name__ == "__main__":
    main()
