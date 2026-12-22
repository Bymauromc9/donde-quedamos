"""Dibuja las gráficas de los experimentos a partir de los CSV de resultados/.

Se ejecuta después de ./experimentos:
    python3 scripts/graficas.py
"""

import csv

import matplotlib

matplotlib.use("Agg")   # guarda las imágenes sin abrir ventanas
import matplotlib.pyplot as plt

CARPETA = "resultados/"


def leer_csv(nombre):
    with open(CARPETA + nombre, encoding="utf-8") as f:
        return list(csv.DictReader(f))


def grafica_dijkstra():
    filas = leer_csv("dijkstra.csv")
    plt.figure(figsize=(7, 4.5))
    for grafo in ("pie", "coche"):
        nodos = [int(f["nodos"]) for f in filas if f["grafo"] == grafo]
        normal = [float(f["ms_normal"]) for f in filas if f["grafo"] == grafo]
        monticulo = [float(f["ms_monticulo"]) for f in filas if f["grafo"] == grafo]
        plt.plot(nodos, normal, "o-", label=f"Normal O(n²), {grafo}")
        plt.plot(nodos, monticulo, "s--", label=f"Montículo, {grafo}")
    plt.yscale("log")
    plt.xlabel("Número de nodos")
    plt.ylabel("Tiempo (ms, escala logarítmica)")
    plt.title("Dijkstra normal y con montículo")
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(CARPETA + "dijkstra.png", dpi=150)
    plt.close()


# Barras de dos valores (justo y eficiente) para cada grupo de la lista
def barras(ax, etiquetas, justo, eficiente, titulo):
    posiciones = range(len(etiquetas))
    ancho = 0.38
    ax.bar([p - ancho / 2 for p in posiciones], justo, ancho, label="Justo")
    ax.bar([p + ancho / 2 for p in posiciones], eficiente, ancho, label="Eficiente")
    ax.set_xticks(list(posiciones))
    ax.set_xticklabels(etiquetas)
    ax.set_ylabel("Minutos (media)")
    ax.set_title(titulo)
    ax.grid(True, axis="y", alpha=0.3)
    ax.legend()


def grafica_criterios():
    filas = leer_csv("criterios.csv")
    etiquetas = [f["amigos"] + " amigos" for f in filas]
    fig, (izq, der) = plt.subplots(1, 2, figsize=(10, 4.5))
    barras(izq, etiquetas,
           [float(f["max_justo"]) for f in filas],
           [float(f["max_eficiente"]) for f in filas],
           "Tiempo del que más tarda")
    barras(der, etiquetas,
           [float(f["suma_justo"]) for f in filas],
           [float(f["suma_eficiente"]) for f in filas],
           "Suma de los tiempos")
    fig.suptitle("Criterio justo y eficiente (100 grupos a pie por caso)")
    fig.tight_layout()
    fig.savefig(CARPETA + "criterios.png", dpi=150)
    plt.close(fig)


def grafica_modos():
    filas = leer_csv("modos.csv")
    etiquetas = [f["modo"] for f in filas]
    fig, (izq, der) = plt.subplots(1, 2, figsize=(10, 4.5))
    barras(izq, etiquetas,
           [float(f["max_justo"]) for f in filas],
           [float(f["max_eficiente"]) for f in filas],
           "Tiempo del que más tarda")
    barras(der, etiquetas,
           [float(f["suma_justo"]) for f in filas],
           [float(f["suma_eficiente"]) for f in filas],
           "Suma de los tiempos")
    fig.suptitle("A pie, en coche y mixto (100 grupos de 3 amigos)")
    fig.tight_layout()
    fig.savefig(CARPETA + "modos.png", dpi=150)
    plt.close(fig)


if __name__ == "__main__":
    grafica_dijkstra()
    grafica_criterios()
    grafica_modos()
    print("Gráficas guardadas en " + CARPETA)
