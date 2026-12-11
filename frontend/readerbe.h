/*
* readerbe.h: 
* Autores: Martín Taormina, Francisco Waterloo
* Versión: 1.0
* Fecha: diciembre de 2026
*/

#ifndef READER_BE_H
#define READER_BE_H

#include "stationsadt.h"

//lee las estaciones de belgica y las manda al tad
int reader_stations_BE(const char *path, stationADT station);

//lee los trenes de belgica y los manda al tad
int reader_trains_BE(const char *path, stationADT station);

#endif