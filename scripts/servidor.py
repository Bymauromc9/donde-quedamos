"""Servidor local de la versión web de ¿Dónde quedamos?

Sirve la página web/index.html, donde se eligen los amigos haciendo clic en
el mapa, y cuando se pulsa "Buscar" ejecuta ./quedamos con esos amigos.

Se ejecuta desde cualquier carpeta, después de compilar con make:
    python3 scripts/servidor.py
y se abre http://localhost:8000 en el navegador.
"""

import json
import os
import subprocess
from http.server import HTTPServer, SimpleHTTPRequestHandler
from urllib.parse import parse_qs, urlparse

PUERTO = 8000
MODOS = ["pie", "coche"]
TIPOS = ["bar", "cafe", "pub", "square", "bus_stop", "tram_stop"]

# Carpeta del proyecto (la de encima de scripts/)
CARPETA = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Programa que crea make: en Windows se llama quedamos.exe
PROGRAMA = os.path.join(CARPETA, "quedamos.exe" if os.name == "nt" else "quedamos")


def leer_amigos(texto):
    """Convierte "lat,lon,modo;lat,lon,modo;..." en la lista de argumentos
    de ./quedamos. Devuelve None si algún dato no es correcto."""
    argumentos = []
    for amigo in texto.split(";"):
        partes = amigo.split(",")
        if len(partes) != 3 or partes[2] not in MODOS:
            return None
        try:
            lat = float(partes[0])
            lon = float(partes[1])
        except ValueError:
            return None
        argumentos += [str(lat), str(lon), partes[2]]
    return argumentos


class Manejador(SimpleHTTPRequestHandler):

    def do_GET(self):
        url = urlparse(self.path)
        if url.path == "/":
            self.send_response(302)
            self.send_header("Location", "/web/index.html")
            self.end_headers()
        elif url.path == "/buscar":
            self.buscar(parse_qs(url.query))
        else:
            super().do_GET()   # ficheros normales: la página y mapa.html

    def buscar(self, parametros):
        amigos = leer_amigos(parametros.get("amigos", [""])[0])
        tipos = parametros.get("tipos", [""])[0]
        if amigos is None:
            self.responder(400, {"error": "Los datos de algún amigo no son correctos"})
            return
        if len(amigos) < 6:   # tres datos por amigo
            self.responder(400, {"error": "Hacen falta al menos dos amigos"})
            return
        if tipos == "" or any(t not in TIPOS for t in tipos.split(",")):
            self.responder(400, {"error": "Elige al menos un tipo de sitio"})
            return

        orden = [PROGRAMA] + amigos + ["--tipo", tipos, "--mapa"]
        resultado = subprocess.run(orden, cwd=CARPETA, capture_output=True,
                                   encoding="utf-8", timeout=120)
        if resultado.returncode != 0:
            error = resultado.stderr + resultado.stdout
            self.responder(500, {"error": error.strip()})
            return
        self.responder(200, {"salida": resultado.stdout})

    def responder(self, codigo, datos):
        cuerpo = json.dumps(datos).encode("utf-8")
        self.send_response(codigo)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(cuerpo)))
        self.end_headers()
        self.wfile.write(cuerpo)


if __name__ == "__main__":
    if not os.path.exists(PROGRAMA):
        print("Primero hay que compilar con make")
    else:
        os.chdir(CARPETA)   # los ficheros se sirven desde la carpeta del proyecto
        # Windows dejaría abrir varios servidores a la vez en el mismo puerto
        HTTPServer.allow_reuse_address = os.name != "nt"
        servidor = HTTPServer(("127.0.0.1", PUERTO), Manejador)
        print(f"Abre http://localhost:{PUERTO} en el navegador (Ctrl+C para parar)")
        servidor.serve_forever()
