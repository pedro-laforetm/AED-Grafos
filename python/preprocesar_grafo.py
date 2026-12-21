# Preprocesado de datos
from pathlib import Path
import osmnx as ox

LUGAR = "Bullas, Murcia, Spain"
SALIDA_GRAPH = Path("../python/data/processed/bullas.graph")

def construir_grafo(lugar: str, ruta_salida: Path) -> None:
	print("1. Creando carpetas...", flush=True)
	ruta_salida.parent.mkdir(parents=True, exist_ok=True)

	print("2. Descargando el mapa...", flush=True)
	grafo = ox.graph_from_place(lugar, network_type="drive", simplify=True)
	print("3. Calculando velocidades...", flush=True)
	grafo = ox.add_edge_speeds(grafo)
	print("4. Calculando tiempos...", flush=True)
	grafo = ox.add_edge_travel_times(grafo)
	
	nodos = list(grafo.nodes(data=True))
	aristas = []
	
	for u, v, _, datos in grafo.edges(keys=True, data=True):
		distancia = float(datos.get("length", 0.0))
		if "travel_time" in datos and datos["travel_time"] is not None:
			tiempo = float(datos["travel_time"])
		else:
			vel_kmh = float(datos.get("speed_kph", 30.0))
			vel_ms = max(vel_kmh * 1000.0 / 3600.0, 0.1)
			tiempo = distancia / vel_ms
			
		nombre_calle = datos.get("name", "")
		if isinstance(nombre_calle, list):
			nombre_calle = " / ".join(str(x) for x in nombre_calle)
		nombre_calle = (
			str(nombre_calle)
			.replace("\t", " ")
			.replace("\r", " ")
			.replace("\n", " ")
			.strip()
		)
		
		if distancia >= 0.0 and tiempo >= 0.0:
			aristas.append((int(u), int(v), tiempo, distancia, nombre_calle))
			
	with ruta_salida.open("w", encoding="utf-8") as f:
		f.write(f"{len(nodos)}\n")
		for nodo_id, attrs in nodos:
			lat = float(attrs["y"])
			lon = float(attrs["x"])
			f.write(f"{int(nodo_id)} {lat:.8f} {lon:.8f}\n")
			
		f.write(f"{len(aristas)}\n")
		for u, v, tiempo, distancia, calle in aristas:
			f.write(f"{u} {v} {tiempo:.4f} {distancia:.4f}\t{calle}\n")
			
	print(f"Grafo de Bullas guardado en {ruta_salida} ({len(nodos)} nodos, {len(aristas)} arcos)")
	

if __name__ == "__main__":
	construir_grafo(LUGAR, SALIDA_GRAPH)
