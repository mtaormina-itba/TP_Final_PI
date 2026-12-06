#include <stdio.h>
#include <stdlib.h>
#include "trainDelaysADT.h"
//seguro estan re mal todos los tads, pero para tener los datos que deben
//contener en general



// lista alfabetica de las estaciones segun el nombre, con la suma de sus delays
struct query1_list{
    char* name_station;
    char *area;
    int departure_delay;
    int arrival_delay;
    struct query1_list* next;
};

typedef struct query1_list * q1_list;


struct query1CDT{
    struct query1_list * first;
    struct query1_list * it;
    int count;

};


struct station{
    int id_estacion;
    char * nombre_estacion;
    char * area;
    char * identificador_area; 
    char * nombre_area;        
    double latitud;
    double longitud;
    int used;
    struct station * next_station;
};


//un vector ordenado a partir de la id ya que el tren solo tiene la id
struct stationCDT{
    struct station * stations;
    size_t station_count;
    size_t station_used;
};





int add_station(stationADT station, int id_estacion, char * nombre_estacion, char * area, char * identificador_area, char * nombre_area, double latitud, double longitud);
void free_station(stationADT station);

// csv tren: tren->id de estacion, segundos -> paso la id a la estacion, 
// saco el nombre, el area y luego se la envio a add_to_query1 para que la guarde en la lista

static char * train_get_name(int estacion_id, int departure_delay, int arrival_delay);
static char * train_get_area(int estacion_id, int departure_delay, int arrival_delay);


static query1ADT add_to_query1_rec(q1_list list, char * nombre_estacion, char* area, int departure_delay, int arrival_delay, int *flag){
    int c;
    if(list == NULL || ( c = strcmp( list->name_station , nombre_estacion ) ) > 0 ){
        q1_list aux = calloc(1, sizeof(struct query1_list));
        aux->area = strdup(area);
        aux->name_station = strdup(nombre_estacion);
        aux->departure_delay += departure_delay;
        aux->arrival_delay += arrival_delay;
        *flag = 1;
        aux->next = list;
        return aux;
    }
    if(c == 0){
        list->departure_delay += departure_delay;
        list->arrival_delay += arrival_delay;
        return list;
    }
    list->next = add_to_query1_rec(list->next, nombre_estacion, area, departure_delay, arrival_delay, flag);
    return list;

}


void add_to_query1(query1ADT query1, stationADT station , int id, int departure_delay, int arrival_delay){

    char *area=station->stations[id].area;
    char *nombre_estacion = station->stations[id].nombre_estacion;
    int flag = 0;
    add_to_query1_rec(query1->first, nombre_estacion, area, departure_delay, arrival_delay, &flag);
    query1->count += flag;
    

}


char * query1_to_string(query1ADT list);


