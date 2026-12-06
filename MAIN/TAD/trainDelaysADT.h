
/*
query 1:

    datos de estaciones de suiza:

        - id_estacion: Identificador único de la estación (Entero)
        - nombre_estacion: Nombre de la estación (String de hasta 30 caracteres)
        - canton: Nombre del área geográfica (String de hasta 22 caracteres)
        - latitud: Latitud de la estación (double)
        - longitud: Longitud de la estación (double)

    ejemplo de estructura:
        id_estacion;nombre_estacion;canton;latitud;longitud
    
    datos de trenes de suiza:
        - fecha: Fecha operativa en formato yyyy-MM-dd (String de 10 caracteres)
        - id_tren: Identificador del tren (String de hasta 28 caracteres)
        - id_estacion: Identificador de la estación del servicio (int)
        - operador: Nombre del operador del servicio (String de hasta 45 caracteres)
        - linea: Nombre de la línea del servicio (String de hasta 7 caracteres)
        - llegada_prevista: Fecha y hora de la llegada prevista del servicio a la estación en formato yyyy-MM-dd HH:mm:ss (String de 19 caracteres)
        - salida_prevista: Fecha y hora de la salida prevista del servicio desde la estación en formato yyyy-MM-dd HH:mm:ss (String de 19 caracteres)
        - demora_llegada_s: Segundos de demora de la llegada del servicio a la estación (int). Si es negativo es porque llegó adelantado.
        - demora_salida_s: Segundos de demora de la salida del servicio desde la estación (int). Si es negativo es porque salió adelantado.
    
    ejemplo de estructura:
        fecha;id_tren;id_estacion;operador;linea;llegada_prevista;salida_prevista;demora_llegada_s;demora_salida_s
    salida query 1:
        - salida de ejemplo: estacion;area;demora_llegada;demora_salida
*/  


/*
output: 
    estacion;area;demora_llegada;demora_salida





OKA OKA YA ENTENDI, hay que hacer que por estacion sepamos la suma total de todos los segundos de 
    atrazo y de adelanto trenes que reicbe



Query 1: Total de segundos de demora de llegada y salida por estación
Donde cada línea de la salida contenga, separados por “;” la estación, el área geográfica de la estación, 
el total de segundos de demora de llegada a la estación y el total de segundos de demora de salida 
de la estación.

En caso de que para una estación no existan servicios de trenes, esa fila no debe listarse.
La información debe listarse ordenada en forma alfabética por estación.
Los valores negativos de segundos de demora (los adelantos) compensan los atrasos, 
entonces es posible que una estación 
tenga un valor negativo de segundos tanto en la llegada como en la salida. 
También es posible que el valor en segundos sea cero.
Nombre del archivo: query1.csv
*/

typedef struct trainCDT * trainADT;
typedef struct stationCDT * stationADT;

stationADT new_station(void);

int add_station(stationADT station, int id_estacion, char * nombre_estacion, char * area, char * identificador_area, char * nombre_area, double latitud, double longitud);


trainADT new_trains(void);

void add_train(trainADT train, char * fecha, char * id_tren, int id_estacion, char * marca, char * linea, char * llegada_prevista, char * salida_prevista, int demora_llegada_s, int demora_salida_s);


void free_train(trainADT train);