#include <stdlib.h>
#include <string.h>
#include "trainDelaysADT.h"

#define BLOQUE 100


struct station{
    size_t id;
    char * name;
    char * area;
    long long arrival_delay;
    long long departure_delay;
    size_t services;
};


//un vector ordenado a partir de la id ya que el tren solo tiene la id, la menor id en 0, 
//la siguiente menor en 1 etc etc luego de ser sorteado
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
    if(station==NULL || name==NULL || area==NULL){
        return 0;
    }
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
    if(station==NULL){
        return;
    }
    for(size_t i = 0; i < station->count; i++){
        free(station->stations[i].area);
        free(station->stations[i].name);
    }
    free(station->stations);
    free(station);
}

//funcion compare para qsort y bsearch
static int compare_by_id(const void *a, const void *b) {
    const struct station *s1 = a;
    const struct station *s2 = b;
    if (s1->id > s2->id)
        return 1;
    if (s1->id < s2->id)
        return -1;
    return 0;
}


static void sorter(stationADT station){
    
    if(station->count>0){
        qsort(station->stations, station->count, sizeof(struct station), compare_by_id);
    }
    station->sorted=1;
}




 int searcher_and_placer_id(stationADT station, size_t id, long long arrival_delay, long long departure_delay){
    if(station==NULL || station->count==0){
        return 0;
    }
    if(station->sorted==0){
        sorter(station);
    }
    struct station key;
    key.id=id;
    struct station * aux;
    aux = bsearch(&key, station->stations, station->count, sizeof(struct station), compare_by_id);
    if(aux==NULL){
        return 0;
    }
    aux->arrival_delay+=arrival_delay;
    aux->departure_delay+=departure_delay;
    aux->services++;
    return 1;
}


