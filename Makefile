FLAGS = -std=c++17 -O2 -Wall

# En Windows los ficheros llevan otro nombre (main.win.o, quedamos.exe) para
# no mezclarlos con los de Linux si se compila en la misma carpeta
ifeq ($(OS),Windows_NT)
SHELL = cmd.exe
O = .win.o
EXE = .exe
PYTHON = py
BORRAR = del /Q /F
else
O = .o
EXE =
PYTHON = python3
BORRAR = rm -f
endif

all: quedamos$(EXE) pruebas$(EXE) experimentos$(EXE)

quedamos$(EXE): main$(O) grafo$(O) dijkstra$(O) quedamos$(O) mapa$(O)
	g++ $(FLAGS) main$(O) grafo$(O) dijkstra$(O) quedamos$(O) mapa$(O) -o quedamos$(EXE)

pruebas$(EXE): pruebas$(O) grafo$(O) dijkstra$(O) quedamos$(O)
	g++ $(FLAGS) pruebas$(O) grafo$(O) dijkstra$(O) quedamos$(O) -o pruebas$(EXE)

experimentos$(EXE): experimentos$(O) grafo$(O) dijkstra$(O) quedamos$(O)
	g++ $(FLAGS) experimentos$(O) grafo$(O) dijkstra$(O) quedamos$(O) -o experimentos$(EXE)

main$(O): src/main.cpp src/grafo.h src/dijkstra.h src/quedamos.h src/mapa.h
	g++ $(FLAGS) -c src/main.cpp -o main$(O)

pruebas$(O): tests/pruebas.cpp src/grafo.h src/dijkstra.h src/quedamos.h
	g++ $(FLAGS) -c tests/pruebas.cpp -o pruebas$(O)

experimentos$(O): src/experimentos.cpp src/grafo.h src/dijkstra.h src/quedamos.h
	g++ $(FLAGS) -c src/experimentos.cpp -o experimentos$(O)

grafo$(O): src/grafo.cpp src/grafo.h
	g++ $(FLAGS) -c src/grafo.cpp -o grafo$(O)

dijkstra$(O): src/dijkstra.cpp src/dijkstra.h src/grafo.h
	g++ $(FLAGS) -c src/dijkstra.cpp -o dijkstra$(O)

quedamos$(O): src/quedamos.cpp src/quedamos.h src/dijkstra.h src/grafo.h
	g++ $(FLAGS) -c src/quedamos.cpp -o quedamos$(O)

mapa$(O): src/mapa.cpp src/mapa.h src/quedamos.h src/grafo.h
	g++ $(FLAGS) -c src/mapa.cpp -o mapa$(O)

web: quedamos$(EXE)
	$(PYTHON) scripts/servidor.py

descargar:
	$(PYTHON) scripts/descargar_datos.py

clean:
	$(BORRAR) *$(O) quedamos$(EXE) pruebas$(EXE) experimentos$(EXE)
