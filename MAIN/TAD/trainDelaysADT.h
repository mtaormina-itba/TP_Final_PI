//query 1: devover en un .csv de forma alfabetica las estaciones con tiempo de demora 
typedef struct query1CDT * query1ADT;
typedef struct stationCDT * stationADT;

stationADT new_station(void);
query1ADT new_query1(void);



int add_station(stationADT station, int id_estacion, char * nombre_estacion, char * area, char * identificador_area, char * nombre_area, double latitud, double longitud);
void free_station(stationADT station);

// csv tren: tren->id de estacion, segundos -> paso la id a la estacion, 
// saco el nombre, el area y luego se la envio a add_to_query1 para que la guarde en la lista

char * train_get_name(int estacion_id, int departure_delay, int arrival_delay);
char * train_get_area(int estacion_id, int departure_delay, int arrival_delay);

void add_to_query1(query1ADT query1, char * nombre_estacion, char* area ,int departure_delay, int arrival_delay);
char * query1_to_string(query1ADT list);

