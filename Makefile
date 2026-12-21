FLAGS = -std=c++17 -O2 -Wall

pruebas: pruebas.o grafo.o dijkstra.o
	g++ $(FLAGS) pruebas.o grafo.o dijkstra.o -o pruebas

pruebas.o: tests/pruebas.cpp src/grafo.h src/dijkstra.h
	g++ $(FLAGS) -c tests/pruebas.cpp

grafo.o: src/grafo.cpp src/grafo.h
	g++ $(FLAGS) -c src/grafo.cpp

dijkstra.o: src/dijkstra.cpp src/dijkstra.h src/grafo.h
	g++ $(FLAGS) -c src/dijkstra.cpp

descargar:
	python3 scripts/descargar_datos.py

clean:
	rm -f *.o pruebas
