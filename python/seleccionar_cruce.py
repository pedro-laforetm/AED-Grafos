
import matplotlib.pyplot as plt
import osmnx as ox
from pathlib import Path
import math

# Rutas de los archivos
CARPETA_BASE = Path(__file__).resolve().parent

archivo_mapa = CARPETA_BASE / "data" / "processed" / "bullas_mapa.graphml"
archivo_cruces = CARPETA_BASE / "cruces.txt"
archivo_seleccion = CARPETA_BASE / "seleccion.txt"

# Cargar el mapa
G_mapa = ox.load_graphml(archivo_mapa)

# Leer los cruces enviados por C++
cruces = []

with open(archivo_cruces, "r", encoding="utf-8") as archivo:
    for linea in archivo:
        id_nodo, latitud, longitud = linea.split()
        cruces.append((int(id_nodo), float(latitud), float(longitud)))

# Dibujar el mapa
fig, ax = ox.plot_graph(
    G_mapa,
    show=False,
    close=False,
    node_size=0,
    edge_color="lightgray",
    edge_linewidth=0.6,
    bgcolor="white"
)

# Dibujar y numerar los cruces
for i, (id_nodo, latitud, longitud) in enumerate(cruces):
    ax.scatter(longitud, latitud, color="red", s=45, zorder=5)
    ax.annotate(
        str(i + 1),
        (longitud, latitud),
        fontsize=9,
        color="blue",
        zorder=6
    )

ax.set_title("Selecciona el cruce haciendo clic sobre él")


seleccion = None
modo_seleccion = False

def al_pulsar_tecla(evento):
    global modo_seleccion

    if evento.key == "enter":
        modo_seleccion = True
        print("Modo selección activado. Haz clic sobre un cruce.")

def al_hacer_clic(evento):
    global seleccion, modo_seleccion

    # Solo seleccionar si hemos pulsado ENTER
    if not modo_seleccion:
        return

    if evento.inaxes != ax:
        return

    x = evento.xdata
    y = evento.ydata

    # Buscar el cruce más cercano
    distancias = [
        math.hypot(longitud - x, latitud - y)
        for _, latitud, longitud in cruces
    ]

    distancia_minima = min(distancias)
    seleccion = distancias.index(distancia_minima)

    if distancia_minima > 0.0005:
        print("Demasiado lejos de un cruce. Pulsa ENTER para intentarlo otra vez.")
        modo_seleccion = False
        return

    with open(archivo_seleccion, "w", encoding="utf-8") as archivo:
        archivo.write(str(seleccion + 1))

    print("Cruce seleccionado:", seleccion + 1)
    plt.close()

# Conectar los eventos del ratón y teclado
fig.canvas.mpl_connect("key_press_event", al_pulsar_tecla)
fig.canvas.mpl_connect("button_press_event", al_hacer_clic)

print("Navega por el mapa libremente.")
print("Pulsa ENTER cuando quieras seleccionar un cruce.")

plt.show()
