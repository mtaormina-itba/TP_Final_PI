#include "readerCH.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//ver si esto debe ser un tad tmb
//expandir esta funcion para todos los csv, armo la base
int reader_stations_CH(const char * path, stationADT station){
    FILE * file = fopen(path, "r");
    if (file == NULL){
        return 0;
    }
    char renglon[256];
    fgets(renglon, sizeof(renglon), file); // descarta el encabezado
    int ok = 1;
    while(ok && fgets( renglon, sizeof(renglon), file) != NULL){
        size_t id_estacion = atoi(strtok(renglon, ";"));
        char * nombre_estacion = strtok(NULL, ";");
        char * canton = strtok(NULL, ";");
        ok = add_station(station, id_estacion, nombre_estacion, canton);
    }
    fclose(file);
    return ok;
}

int reader_trains_CH(const char * path, stationADT station){
    FILE * file = fopen(path , "r");
    if (file == NULL){
        return 0;
    }
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){
        char * fecha = strtok(renglon, ";");
        char * id_tren = strtok(NULL, ";");
        size_t id_estacion = atoi(strtok(NULL, ";"));
        char * operador = strtok(NULL, ";");
        char * linea = strtok(NULL, ";");
        char * llegada_prevista = strtok(NULL, ";");
        strtok(NULL, ";");   // salida prevista, no se usa
        int demora_llegada = atoi(strtok(NULL, ";"));
        int demora_salida = atoi(strtok(NULL, ";"));
        char * fecha_llegada=strtok(llegada_prevista, " ");
        int hora=atoit(strtok(NULL, ":"));
        int fecha_año=atoi(strtok(fecha_llegada, "-"));
        int fecha_mes=atoi(strtok(fecha_llegada, "-"));
        int fecha_dia=atoi(strtok(fecha_llegada, " "));

        add_delays(station, id_estacion, demora_llegada, demora_salida, hora);
    }
    fclose(file);
    return 1;
}

   

