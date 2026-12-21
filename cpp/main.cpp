#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <string>
#include <limits>
#include <cstdlib>
#include "Grafo.h"

using namespace std;

int main() {
	
	Grafo grafo;
	
	if (!grafo.cargarDesdeArchivo("../python/data/processed/bullas.graph")) {
		cout << "No se pudo cargar el grafo." << endl;
		return 1;
	}
	
	long long origen, destino;
	string nombreCalle;
	vector<long long> cruces;
	int opcion;

	// Seleccionar calle de origen
	cout << "Introduce la calle de origen: ";
	getline(cin, nombreCalle);

	cruces = grafo.buscarCrucesPorCalle(nombreCalle);

	if (cruces.empty()) {
		cout << "No se ha encontrado esa calle." << endl;
		return 1;
	}

	// Guardar los cruces disponibles para Python
	ofstream archivoCruces("../python/cruces.txt");

for (size_t i = 0; i < cruces.size(); i++) {

    double latitud, longitud;

    grafo.obtenerCoordenadas(cruces[i], latitud, longitud);

    archivoCruces << cruces[i] << " "
                  << latitud << " "
                  << longitud << endl;
}

	archivoCruces.close();
	
	remove("../python/seleccion.txt");

	// Abrir el mapa para seleccionar el cruce
	system("py ..\\python\\seleccionar_cruce.py");

	// Leer el cruce seleccionado
	ifstream archivoSeleccion("../python/seleccion.txt");

	if (!(archivoSeleccion >> opcion)) {
		cout << "No se ha seleccionado ningun cruce." << endl;
		return 1;
	}

	archivoSeleccion.close();

	if (opcion < 1 || opcion > cruces.size()) {
		cout << "Seleccion no valida." << endl;
		return 1;
	}

	origen = cruces[opcion - 1];

	// Limpiar el salto de linea
	cin.ignore(numeric_limits<streamsize>::max(), '\n');


	// Seleccionar calle de destino
	cout << "\nIntroduce la calle de destino: ";
	getline(cin, nombreCalle);

	cruces = grafo.buscarCrucesPorCalle(nombreCalle);

	if (cruces.empty()) {
		cout << "No se ha encontrado esa calle." << endl;
		return 1;
	}

	// Guardar los cruces disponibles para Python
	archivoCruces.open("../python/cruces.txt");

for (size_t i = 0; i < cruces.size(); i++) {

    double latitud, longitud;

    grafo.obtenerCoordenadas(cruces[i], latitud, longitud);

    archivoCruces << cruces[i] << " "
                  << latitud << " "
                  << longitud << endl;
}

	archivoCruces.close();
	
	remove("../python/seleccion.txt");

	// Abrir el mapa para seleccionar el cruce
	system("py ..\\python\\seleccionar_cruce.py");

	// Leer el cruce seleccionado
	archivoSeleccion.open("../python/seleccion.txt");

	if (!(archivoSeleccion >> opcion)) {
		cout << "No se ha seleccionado ningun cruce." << endl;
		return 1;
	}

	archivoSeleccion.close();

	if (opcion < 1 || opcion > cruces.size()) {
		cout << "Seleccion no valida." << endl;
		return 1;
	}

	destino = cruces[opcion - 1];
	
	vector<long long> camino;
	double tiempoTotal;
	
	auto inicio = chrono::high_resolution_clock::now();

	if (grafo.dijkstra(origen, destino, camino, tiempoTotal)) {

		auto inicio = chrono::high_resolution_clock::now();

		bool encontrado = grafo.dijkstra(
			origen, destino, camino, tiempoTotal
		);

		auto fin = chrono::high_resolution_clock::now();

		double tiempoEjecucion =
			chrono::duration<double, milli>(fin - inicio).count();

		if (encontrado) {
		
			cout << "\nRuta encontrada:" << endl;

			for (size_t i = 0; i < camino.size(); i++) {
				cout << camino[i];

				if (i < camino.size() - 1) {
					cout << " -> ";
				}
			}
		
			ofstream archivoRuta("ruta.txt");

			for (size_t i = 0; i < camino.size(); i++) {
			archivoRuta << camino[i] << endl;
			}

			archivoRuta.close();
			
			system("py ..\\python\\visualizar_grafo.py");
			
			// Mostrar los nombres de las calles
			grafo.mostrarNombresCalles(camino);

			cout << "\nTiempo total: " << tiempoTotal << " segundos" << endl;
			
			cout << "Tiempo de ejecucion de Dijkstra: "
     << tiempoEjecucion << " milisegundos" << endl;

		} else {
			cout << "No existe una ruta entre esos cruces." << endl;
		}
	}
	
	return 0;
}
