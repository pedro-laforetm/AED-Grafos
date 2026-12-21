# Sistema de cálculo de rutas más rápidas en Bullas mediante Dijkstra

## 1. Descripción del proyecto

Este proyecto permite calcular la ruta más rápida entre dos cruces de la red viaria de Bullas (Murcia), utilizando el algoritmo de Dijkstra.

El grafo es dirigido y ponderado, y el peso de sus aristas representa el tiempo estimado de recorrido.

El proyecto utiliza:
- **C++:** representación del grafo y ejecución del algoritmo de Dijkstra.
- **Python:** preprocesamiento de los datos y visualización de mapas.
- **OpenStreetMap:** fuente de los datos de la red viaria.

## 2. Requisitos previos

Para ejecutar el proyecto se necesita:

- Windows 10 o Windows 11.
- Python 3 instalado.
- Compilador C++ con soporte para C++11 o superior (por ejemplo, MinGW g++).
- Conexión a Internet para generar los datos geográficos por primera vez, si no se incluyen los archivos procesados.

### Instalación de las bibliotecas de Python

Abrir PowerShell y ejecutar:

```powershell
py -m pip install matplotlib networkx osmnx
```

Comprobar que el compilador está disponible:

```powershell
g++ --version
```

## 3. Estructura del proyecto

La carpeta del proyecto debe mantener una estructura similar a esta:

```text
Proyecto/
│
├── cpp/
│   ├── main.cpp
│   ├── Grafo.cpp
│   ├── Grafo.h
│   └── main.exe
│
└── python/
    ├── preprocesar_grafo.py
    ├── visualizar_grafo.py
    ├── seleccionar_cruce.py
    │
    └── data/
        └── processed/
            ├── bullas.graph
            └── bullas_mapa.graphml
```

Es importante mantener los nombres de los archivos y las carpetas, ya que el programa utiliza rutas relativas para acceder a ellos.

## 4. Preparación de los datos

Si los archivos procesados no están incluidos en la entrega, primero hay que generar los datos.

Abrir PowerShell, situarse en la carpeta `python` y ejecutar:

```powershell
py preprocesar_grafo.py
```

Este proceso descarga la red viaria de Bullas desde OpenStreetMap, calcula los tiempos estimados de recorrido y genera el archivo `bullas.graph`.

También debe estar disponible `bullas_mapa.graphml`, utilizado para representar las carreteras con sus geometrías originales.

Una vez generados y guardados estos archivos, no es necesario repetir la descarga en cada ejecución.

## 5. Compilación del programa

Abrir PowerShell y acceder a la carpeta `cpp`:

```powershell
cd ruta\al\Proyecto\cpp
```

Compilar los archivos C++:

```powershell
g++ -Wall -o main.exe main.cpp Grafo.cpp
```

Si la compilación termina correctamente, se generará el ejecutable `main.exe`.

## 6. Ejecución del programa

Desde la misma carpeta `cpp`, ejecutar:

```powershell
.\main.exe
```

El funcionamiento es el siguiente:

1. Introducir el nombre de la calle de origen.
2. Se abrirá una ventana de Python con un mapa de Bullas y los cruces disponibles numerados.
3. Se puede utilizar el zoom y desplazarse por el mapa.
4. Pulsar ENTER para activar el modo de selección.
5. Hacer clic sobre el cruce deseado.
6. Repetir el procedimiento para seleccionar la calle y el cruce de destino.
7. El programa ejecutará Dijkstra y mostrará la ruta calculada, las indicaciones y los tiempos correspondientes.
8. Se abrirá una ventana con la representación gráfica de la ruta.

## 7. Archivos generados durante la ejecución

El programa utiliza y genera algunos archivos auxiliares:

- `cruces.txt`: contiene los cruces disponibles para la selección.
- `seleccion.txt`: almacena el cruce elegido en el mapa.
- `ruta.txt`: contiene los identificadores de los nodos que forman la ruta calculada.
- `ruta_bullas.png`: imagen de la ruta representada.

Estos archivos se generan o actualizan durante el funcionamiento del programa.

## 8. Posibles problemas

**El comando `py` no funciona**

Comprobar que Python está instalado y añadido correctamente al PATH de Windows.

**El comando `g++` no funciona**

Comprobar que MinGW está instalado y que su carpeta `bin` está incluida en la variable PATH.

**No se abre el mapa**

Comprobar que están instaladas las bibliotecas de Python y que los archivos GraphML y de datos se encuentran en las carpetas correspondientes.

**No se encuentra el grafo**

Comprobar que se ha ejecutado el preprocesamiento o que los archivos de datos están incluidos en la entrega.

## 9. Fuente de los datos

Los datos geográficos utilizados proceden de OpenStreetMap.

https://www.openstreetmap.org/

© OpenStreetMap contributors.
