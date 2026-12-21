#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

// Carretera
struct Arista {
	int destino;
	double tiempo;
	double distancia;
	string calle;
};

// Cruce
struct Nodo {
	long long id;
	double latitud;
	double longitud;
};

// Grafo mediante listas de adyacencia
class Grafo {
private:
	vector<Nodo> nodos;
	vector<vector<Arista>> adyacencia;
	
	// Relación entre nuestros nodos
	// y el ID real de OpenStreetMap
	unordered_map<long long, int> indice;
	
public:
	Grafo();
	
	// Cargar el grafo desde un archivo
	bool cargarDesdeArchivo(const string& nombreArchivo);
	
	void mostrarNombresCalles(const vector<long long>& camino) const;
	
	vector<long long> buscarCrucesPorCalle(const string& nombreCalle) const;
	
	bool obtenerCoordenadas(long long id, double& latitud, double& longitud) const;
	
	bool dijkstra(long long idOrigen, long long idDestino,
              vector<long long>& camino, double& tiempoTotal);
	
};

#endif

