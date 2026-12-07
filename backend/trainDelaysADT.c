#include <stdlib.h>
#include <string.h>
#include "trainDelaysADT.h"

#define BLOQUE 100


struct station{
    size_t id;
    char * name;
    char * area;
    long arrival_delay;
    long departure_delay;
    size_t services;
};


//un vector indexado a partir de la id ya que el tren solo tiene la id
struct stationCDT{
    struct station * stations;
    size_t count;  // estaciones cargadas
    size_t capacity; // lugares reservados
    int sorted; // ordenado por id
};

stationADT new_station(void){
    
    return calloc(1, sizeof(struct stationCDT));
}


int add_station(stationADT station, size_t id, const char * name, const char * area){

    if (station->count == station->capacity){
        struct station * aux = realloc(station->stations, (station->capacity + BLOQUE) * sizeof(struct station));
        if (aux == NULL){
            return 0;
        }
        station->stations = aux;
        station->capacity += BLOQUE;
    }

    char * name_copy = strdup(name);
    char * area_copy = strdup(area);
    if (name_copy == NULL || area_copy == NULL){
        free(name_copy);
        free(area_copy);
        return 0;
    }

    struct station * new = &station->stations[station->count];
    new->id = id;
    new->name = name_copy;
    new->area = area_copy;
    new->arrival_delay = 0;
    new->departure_delay = 0;
    new->services = 0;

    station->count++;
    station->sorted = 0;
    return 1;
}

void free_station(stationADT station){
    
    for(size_t i = 0; i < station->count; i++){
        free(station->stations[i].area);
        free(station->stations[i].name);
    }
    free(station->stations);
    free(station);
}

