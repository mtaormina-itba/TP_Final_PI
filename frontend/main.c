#if defined(BE) && defined(CH)
    #error "Definir solo uno: -DBE o -DCH"
#elif !defined(BE) && !defined(CH)
    #error "Falta definir el pais: compilar con -DBE o -DCH"
#endif

#include <stdio.h>
#include <stdlib.h>

#if defined (BE)
    #include "readerBE.h"
    #define READ_STATIONS reader_stations_BE
    #define READ_TRAINS reader_trains_BE

#else
    #include "readerCH.h"
    #define READ_STATIONS reader_stations_CH
    #define READ_TRAINS reader_trains_CH
#endif




int main(int count, char * paths[]){
    if (count != 3){
        fprintf(stderr, "Error: Metodo de uso: ejecutable estaciones.csv trenes.csv\n");
        return 1;
    }

    stationADT station = new_station();
    if (station == NULL){
        fprintf(stderr, "Error: No hay memoria\n");
        return 1;
    }

    int ok = READ_STATIONS(paths[1], station) && READ_TRAINS(paths[2], station);
    if (!ok){
        fprintf(stderr, "Error: No se pudieron procesar los archivos\n");
    }
    free_station(station);
    return !ok;
}
