FLAGS = -std=c++17 -O2 -Wall

all: quedamos pruebas

quedamos: main.o grafo.o dijkstra.o quedamos.o mapa.o
	g++ $(FLAGS) main.o grafo.o dijkstra.o quedamos.o mapa.o -o quedamos

pruebas: pruebas.o grafo.o dijkstra.o quedamos.o
	g++ $(FLAGS) pruebas.o grafo.o dijkstra.o quedamos.o -o pruebas

main.o: src/main.cpp src/grafo.h src/dijkstra.h src/quedamos.h src/mapa.h
	g++ $(FLAGS) -c src/main.cpp

pruebas.o: tests/pruebas.cpp src/grafo.h src/dijkstra.h src/quedamos.h
	g++ $(FLAGS) -c tests/pruebas.cpp

grafo.o: src/grafo.cpp src/grafo.h
	g++ $(FLAGS) -c src/grafo.cpp

dijkstra.o: src/dijkstra.cpp src/dijkstra.h src/grafo.h
	g++ $(FLAGS) -c src/dijkstra.cpp

quedamos.o: src/quedamos.cpp src/quedamos.h src/dijkstra.h src/grafo.h
	g++ $(FLAGS) -c src/quedamos.cpp

mapa.o: src/mapa.cpp src/mapa.h src/quedamos.h src/grafo.h
	g++ $(FLAGS) -c src/mapa.cpp

descargar:
	python3 scripts/descargar_datos.py

clean:
	rm -f *.o quedamos pruebas
