import matplotlib.pyplot as plt
import networkx as nx
import osmnx as ox
import matplotlib.pyplot as plt
from pathlib import Path

# Rutas de los archivos
# Obtener la carpeta donde está este script
CARPETA_BASE = Path(__file__).resolve().parent

# Archivo del grafo
archivo_grafo = CARPETA_BASE / "data" / "processed" / "bullas.graph"

# Archivo generado por C++
archivo_ruta = CARPETA_BASE.parent / "cpp" / "ruta.txt"

# Leer el grafo
G = nx.DiGraph()

# Cargar el mapa detallado de Bullas
archivo_mapa = CARPETA_BASE / "data" / "processed" / "bullas_mapa.graphml"

print("Cargando mapa detallado...")
G_mapa = ox.load_graphml(archivo_mapa)

with open(archivo_grafo, "r", encoding="utf-8") as archivo:
    num_nodos = int(archivo.readline())

    coordenadas = {}

    for _ in range(num_nodos):
        linea = archivo.readline().split()
        id_nodo = int(linea[0])
        latitud = float(linea[1])
        longitud = float(linea[2])

        coordenadas[id_nodo] = (longitud, latitud)
        G.add_node(id_nodo, pos=(longitud, latitud))

    num_aristas = int(archivo.readline())

    for _ in range(num_aristas):
        linea = archivo.readline().split()
        origen = int(linea[0])
        destino = int(linea[1])

        G.add_edge(origen, destino)

# Leer la ruta calculada por C++
with open(archivo_ruta, "r", encoding="utf-8") as archivo:
    ruta = [int(linea.strip()) for linea in archivo]

print("Ruta cargada:", ruta)

# Dibujar el mapa con las geometrías originales de OpenStreetMap
fig, ax = ox.plot_graph_route(
    G_mapa,
    ruta,
    route_color="red",
    route_linewidth=4,
    node_size=0,
    bgcolor="white",
    show=False,
    close=False
)

# Obtener las coordenadas del origen y destino
origen = G_mapa.nodes[ruta[0]]
destino = G_mapa.nodes[ruta[-1]]

# Marcar el origen en verde
ax.scatter(
    origen["x"], origen["y"],
    color="green",
    s=70,
    label="Origen",
    zorder=5
)

# Marcar el destino en azul
ax.scatter(
    destino["x"], destino["y"],
    color="blue",
    s=70,
    label="Destino",
    zorder=5
)

# Ajustar el encuadre a la ruta
margen = 0.002

ax.set_xlim(
    min(G_mapa.nodes[n]["x"] for n in ruta) - margen,
    max(G_mapa.nodes[n]["x"] for n in ruta) + margen
)

ax.set_ylim(
    min(G_mapa.nodes[n]["y"] for n in ruta) - margen,
    max(G_mapa.nodes[n]["y"] for n in ruta) + margen
)

ax.set_title("Ruta más rápida en Bullas - Dijkstra")
ax.legend()

# Guardar y mostrar
plt.savefig("ruta_bullas.png", dpi=300, bbox_inches="tight")
plt.show()
