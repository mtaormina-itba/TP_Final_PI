#ifndef TRAIN_DELAYS_ADT_H
#define TRAIN_DELAYS_ADT_H

#include <stdlib.h>

typedef struct stationCDT * stationADT;

stationADT new_station(void);

// Agrega una estación. Precondición: el id no fue agregado antes.
// Retorna 1 si pudo, 0 si no hay memoria.
int add_station(stationADT station, size_t id, const char * name, const char * area);

void free_station(stationADT station);

#endif