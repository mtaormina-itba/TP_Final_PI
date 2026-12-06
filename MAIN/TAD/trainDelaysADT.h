//query 1: devover en un .csv de forma alfabetica las estaciones con tiempo de demora 

typedef struct trainCDT * trainADT;
typedef struct stationCDT * stationADT;

stationADT new_station(void);

int add_station(stationADT station, int id_estacion, char * nombre_estacion, char * area, char * identificador_area, char * nombre_area, double latitud, double longitud);

char * query1();

char * query2();

char * query3();

trainADT new_train(void);

void add_train(trainADT train, char * fecha, char * id_tren, int id_estacion, char * marca, char * linea, char * llegada_prevista, char * salida_prevista, int demora_llegada_s, int demora_salida_s);


void free_train(trainADT train);

void free_station(stationADT station);