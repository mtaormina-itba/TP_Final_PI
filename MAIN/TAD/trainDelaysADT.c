#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trainDelaysADT.h"
//seguro estan re mal todos los tads, pero para tener los datos que deben
//contener en general



// lista alfabetica de las estaciones segun el nombre, con la suma de sus delays
struct query1_list{
    char * name_station;
    char * area;
    int departure_delay;
    int arrival_delay;
    struct query1_list * next;
};

typedef struct query1_list * q1_list;


struct query1CDT{
    struct query1_list * first;
    struct query1_list * it;
    size_t count;

};


struct station{
    char * nombre_estacion;
    char * area;
    double latitud;
    double longitud;
    size_t id_estacion;
    int used;
};


//un vector indexado a partir de la id ya que el tren solo tiene la id
struct stationCDT{
    struct station * stations;
    size_t station_count;
    size_t station_used;
};





int add_station(stationADT station, size_t id_estacion, char * nombre_estacion, char * area, double latitud, double longitud){

    if (id_estacion > station->station_count){
        station->stations = realloc(station->stations, id_estacion * sizeof(station->stations));
        for (int i = station->station_count; i < id_estacion; i++){
            station->stations[i].area = NULL;
            station->stations[i].nombre_estacion = NULL;
            station->stations[i].latitud = 0;
            station->stations[i].longitud = 0;
        }
       station->station_count = id_estacion;
    }

    if (station->stations[id_estacion].used){
        return 0;
    }

    if (nombre_estacion == NULL || area == NULL){
        exit(1);
    }

    station->stations[id_estacion].nombre_estacion = strdup(nombre_estacion);
    station->stations[id_estacion].area = strdup(area);
    station->stations[id_estacion].latitud = latitud;
    station->stations[id_estacion].longitud = longitud;
    station->stations[id_estacion].used = 1;
    station->station_used++;
    return 1;
}

void free_station(stationADT station){
    
    free(station->stations);
    free(station);
}

// csv tren: tren->id de estacion, segundos -> paso la id a la estacion, 
// saco el nombre, el area y luego se la envio a add_to_query1 para que la guarde en la lista

static char * train_get_name(int estacion_id, int departure_delay, int arrival_delay);
static char * train_get_area(int estacion_id, int departure_delay, int arrival_delay);


static q1_list add_to_query1_rec(q1_list list, char * nombre_estacion, char * area, int departure_delay, int arrival_delay, int * flag){
    int c;
    if(list == NULL || (c = strcmp(list->name_station, nombre_estacion)) > 0){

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

    if (id > station->station_count || !station->stations[id].used){
        exit(1);
    }  
    char * area = station->stations[id].area;
    char * nombre_estacion = station->stations[id].nombre_estacion;
    int flag = 0;
    query1->first = add_to_query1_rec(query1->first, nombre_estacion, area, departure_delay, arrival_delay, &flag);
    query1->count += flag;
    

}


char * query1_to_string(query1ADT list);


