/*
* readerch.h: 
* Autores: Martín Taormina, Francisco Waterloo
* Versión: 1.0
* Fecha: diciembre de 2026
*/

#ifndef READER_CH_H
#define READER_CH_H

#include "stationsadt.h"

// Lee el CSV de estaciones de Suiza y las carga en el TAD.
// Devuelve 1 si pudo leer todo, 0 si no pudo abrir el archivo o no hubo memoria.
int reader_stations_CH(const char *path, stationADT station);

// Lee el CSV de viajes de Suiza y carga las queries 1, 2 y 3.
// Las lineas mal formadas y las estaciones inexistentes se ignoran.
// Devuelve 1 si pudo leer todo, 0 si no pudo abrir el archivo o no hubo memoria.
int reader_trains_CH(const char *path, stationADT station);

#endif