#ifndef READER_BE_H
#define READER_BE_H

#include "stationsADT.h"


int reader_stations_BE(const char * path, stationADT station);


int reader_trains_BE(const char * path, stationADT station);

#endif