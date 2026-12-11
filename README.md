# TPE Final – Programación Imperativa (72.31) – 2do cuatrimestre 2026

Procesamiento de datos de servicios ferroviarios de Suiza (CH) y Bélgica (BE).
Se resuelven las queries 1, 2 y 3 (primera fecha, grupo de 2 integrantes).

## Autores
- Martín Taormina - Legajo 66383 - mtaormina@itba.edu.ar
- Francisco Waterloo - Legajo 66713 - fwaterloo@itba.edu.ar

## Estructura del proyecto

### `backend/`
- `stationsadt.h` / `stationsadt.c`: TAD que almacena las estaciones y acumula
  los datos de cada query. No conoce el formato de los archivos ni llama al frontend.
  - Estaciones en un vector dinámico ordenado por id (búsqueda con `bsearch`).
  - Query 1: demoras de llegada y salida acumuladas por estación.
  - Query 2: lista ordenada de áreas, cada una con contadores por hora (0 a 23).
  - Query 3: vector ordenado por operador y línea con el servicio de mayor demora,
    insertado con búsqueda binaria.
  - Los viajes no se guardan: se procesan a medida que se leen.

### `frontend/`
- `main.c`: valida los argumentos, invoca a los readers y escribe los archivos
  de salida. El país se elige al compilar con `-D CH` o `-D BE`.
- `readerch.h` / `readerch.c`: lectura de los CSV de Suiza.
- `readerbe.h` / `readerbe.c`: lectura de los CSV de Bélgica.
- `csvutils.h` / `csvutils.c`: separación de una línea en campos, común a ambos readers.

### `frontend/CTABLE/`
- `htmlTable.h` / `htmlTable.c`: biblioteca de la cátedra para generar tablas HTML,
  incluida sin modificaciones.

### Raíz
- `makefile`: compila los dos ejecutables.
- `.gitignore`: excluye ejecutables, objetos, CSV y archivos de salida.

## Requisitos
- Linux, `gcc` con soporte de `-std=c23` (versión 14 o superior).

## Compilación
    make            # genera trainsCH y trainsBE
    make trainsCH   # solo Suiza
    make trainsBE   # solo Bélgica
    make clean      # borra ejecutables, objetos y salidas

Flags: `-pedantic -std=c23 -Wall -Wextra -fsanitize=address -g`.
`htmlTable.c` se compila aparte con `-Wno-sign-compare`, porque la biblioteca de la
cátedra no puede modificarse. El resto del código se compila sin warnings.

## Ejecución
    ./trainsCH <archivo_estaciones> <archivo_viajes>
    ./trainsBE <archivo_estaciones> <archivo_viajes>

Ejemplo:

    ./trainsCH stationsCH.csv trainsCH.csv

Los nombres de los archivos no son fijos: se toman de los argumentos.

## Salida
Los archivos se generan en el directorio desde el que se invoca el programa.
Para que queden en el mismo directorio que el ejecutable, como pide el enunciado,
hay que ejecutarlo desde esa carpeta (por ejemplo, `./trainsCH ...`).

| Query | Archivos | Contenido |
|-------|----------|-----------|
| 1 | `query1.csv`, `query1.html` | Demora total de llegada y salida por estación |
| 2 | `query2.csv`, `query2.html` | Servicios adelantados, puntuales y demorados por área y hora |
| 3 | `query3.csv`, `query3.html` | Servicio con mayor demora de llegada por operador y línea |

## Manejo de errores
- Cantidad de argumentos incorrecta, archivo que no se puede abrir o falta de
  memoria: se informa por `stderr` y el programa termina con un código distinto de 0.
- Líneas mal formadas y viajes a estaciones inexistentes: se ignoran.