#include "Grafo.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <set>

using namespace std;

// Constructor
Grafo::Grafo() {
}

// Cargar el grafo desde un archivo
bool Grafo::cargarDesdeArchivo(const string& nombreArchivo) {
	
	ifstream archivo(nombreArchivo);
	
	// Comprobar si se ha abierto correctamente
	if (!archivo.is_open()) {
		cout << "Error al abrir el archivo." << endl;
		return false;
	}
	
	int numNodos;
	
	// Leer número de nodos
	archivo >> numNodos;
	archivo.ignore();
	
	// Leer nodos
	for (int i=0; i<numNodos; i++) {
		
		string linea;
		getline(archivo, linea);
		
		istringstream entrada(linea);
		
		Nodo nodo;
		
		entrada >> nodo.id >> nodo.latitud >> nodo.longitud;
		
		// Relación entre id y posición
		indice[nodo.id] = i;
		
		// Guardar el nodo
		nodos.push_back(nodo);
		
		// Crear lista de adyacencia vacía
		adyacencia.push_back(vector<Arista>());
	}
	
	int numAristas;
	
	// Leer número de Aristas
	archivo >> numAristas;
	archivo.ignore();
	
	// Leer aristas
	for (int i=0; i<numAristas; i++) {
			
		string linea;
		getline(archivo, linea);
			
		istringstream entrada(linea);
			
		long long origen;
		long long destino;
			
		Arista arista;
			
		entrada >> origen >> destino >> arista.tiempo >> arista.distancia;
			
		// Leer nombre de la calle
		getline(entrada, arista.calle);
		
		// Eliminar espacios y tabuladores iniciales
		size_t inicio = arista.calle.find_first_not_of(" \t");
		
		if (inicio == string::npos) {
			arista.calle = "";
		} else {
			arista.calle = arista.calle.substr(inicio);
		}
		
		// Convertir IDs en posiciones
		int posOrigen = indice[origen];
		int posDestino = indice[destino];
		
		// Guardar arista en la lista de origen
		arista.destino = posDestino;
		
		adyacencia[posOrigen].push_back(arista);
	}
	
	archivo.close();
	
	cout << "Grafo cargado correctamente." << endl;
	cout << "Nodos: " << nodos.size() << endl;
	
	int totalAristas = 0;
	
	for (size_t i=0; i<adyacencia.size(); i++) {
		totalAristas += adyacencia[i].size();
	}
	
	cout << "Aristas: " << totalAristas << endl;
	
	return true;	
}

bool Grafo::dijkstra(long long idOrigen, long long idDestino,
                     vector<long long>& camino, double& tiempoTotal) {
						 
	camino.clear();
	tiempoTotal = 0;

    // Comprobar que existen el origen y el destino
    if (indice.find(idOrigen) == indice.end() ||
        indice.find(idDestino) == indice.end()) {
        return false;
    }

    int origen = indice[idOrigen];
    int destino = indice[idDestino];

    int n = nodos.size();

    // Inicializar las estructuras de Dijkstra
    vector<double> D(n, numeric_limits<double>::infinity());
    vector<int> P(n, -1);
    vector<bool> S(n, false);

    // El coste para llegar al origen es 0
    D[origen] = 0;
    
    while (true) {

       int v = -1;
       double minimo = numeric_limits<double>::infinity();

       for (int i = 0; i < n; i++) {
           if (!S[i] && D[i] < minimo) {
               minimo = D[i];
               v = i;
           }
       }

       if (v == -1) {
           return false;
       }

       S[v] = true;

       if (v == destino) {
           break;
       }
       
       // Recorrer los nodos adyacentes de v
		for (size_t i = 0; i < adyacencia[v].size(); i++) {

			int w = adyacencia[v][i].destino;

			// Comprobar si w no ha sido seleccionado
			if (!S[w]) {

				double nuevoCoste = D[v] + adyacencia[v][i].tiempo;

				// Si encontramos un camino mejor, actualizar
				if (nuevoCoste < D[w]) {
					D[w] = nuevoCoste;
					P[w] = v;
				}
			}
		}
	}
    // Guardar el tiempo total del recorrido
	tiempoTotal = D[destino];

	// Reconstruir el camino desde el destino
	int actual = destino;

	while (actual != -1) {
		camino.push_back(nodos[actual].id);
		actual = P[actual];
	}

	// Invertir el camino para obtener origen -> destino
	reverse(camino.begin(), camino.end());

	return true;
}

void Grafo::mostrarNombresCalles(const vector<long long>& camino) const {

    cout << "\nIndicaciones de la ruta:" << endl;

    for (size_t i = 0; i < camino.size() - 1; i++) {

        // Obtener las posiciones de los dos cruces
        int origen = indice.at(camino[i]);
        int destino = indice.at(camino[i + 1]);

        // Buscar la carretera entre ambos cruces
        double menorTiempo = numeric_limits<double>::infinity();
        string nombreCalle = "Calle sin nombre";

        for (size_t j = 0; j < adyacencia[origen].size(); j++) {

            if (adyacencia[origen][j].destino == destino &&
                adyacencia[origen][j].tiempo < menorTiempo) {

                menorTiempo = adyacencia[origen][j].tiempo;
                nombreCalle = adyacencia[origen][j].calle;

                if (nombreCalle.empty()) {
                    nombreCalle = "Calle sin nombre";
                }
            }
        }

        cout << i + 1 << ". Continuar por " << nombreCalle << endl;
    }
}

vector<long long> Grafo::buscarCrucesPorCalle(const string& nombreCalle) const {

    // Guardar los cruces encontrados sin repetirlos
    set<long long> cruces;

    // Recorrer todos los nodos del grafo
    for (size_t i = 0; i < adyacencia.size(); i++) {

        // Recorrer las aristas que salen de cada nodo
        for (size_t j = 0; j < adyacencia[i].size(); j++) {

            // Comprobar si la arista pertenece a la calle buscada
            if (adyacencia[i][j].calle == nombreCalle) {

                // Añadir el cruce de origen
                cruces.insert(nodos[i].id);

                // Añadir el cruce de destino
                int destino = adyacencia[i][j].destino;
                cruces.insert(nodos[destino].id);
            }
        }
    }

    // Convertir el conjunto en un vector
    return vector<long long>(cruces.begin(), cruces.end());
}
    
// Obtener las coordenadas de un cruce
bool Grafo::obtenerCoordenadas(long long id, double& latitud, double& longitud) const {

    // Comprobar si existe el cruce
    if (indice.find(id) == indice.end()) {
        return false;
    }

    // Obtener la posición del nodo
    int posicion = indice.at(id);

    // Recuperar sus coordenadas
    latitud = nodos[posicion].latitud;
    longitud = nodos[posicion].longitud;

    return true;
}
