#include "readerBE.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//ver si esto debe ser un tad tmb
//expandir esta funcion para todos los csv, armo la base
int reader_stations_BE(const char * path, stationADT station){
    FILE * file = fopen(path , "r");
    if (file == NULL){
        return 0;
    }
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    int ok = 1;
    while(ok && fgets(renglon, sizeof(renglon), file ) != NULL){
        size_t id_estacion = atoi(strtok(renglon, ";"));
        char * nombre_estacion = strtok(NULL, ";");
        char * area = strtok(NULL, ";");
        strtok(area, "-");                      // descarta el número
        char * nombre_area = strtok(NULL, "");  // el resto es el nombre
        ok = add_station(station, id_estacion, nombre_estacion, nombre_area);
    }
    fclose(file);
    return ok;
} 

int reader_trains_BE(const char * path, stationADT station){
    FILE * file = fopen(path , "r"); //este file debe ser por cada 
    if (file == NULL){
        return 0;
    }
    char renglon[256]; 
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){
        char * fecha = strtok(renglon, ";");
        char * id_tren = strtok(NULL, ";");
        char * operador = strtok(NULL, ";");
        char * linea = strtok(NULL, ";");
        size_t id_estacion = atoi(strtok(NULL, ";"));
        char * fecha_lleg = strtok(NULL, ";");
        char * hora_lleg = strtok(NULL, ";");
        strtok(NULL, ";");   // fecha de salida, no se usa
        strtok(NULL, ";");   // hora de salida, no se usa
        int demora_llegada = atoi(strtok(NULL, ";"));
        int demora_salida = atoi(strtok(NULL, ";"));
        int hora = atoi(strtok(hora_lleg, ":"));
        add_delays(station, id_estacion, demora_llegada, demora_salida, hora);
    }
    fclose(file);
    return 1;
}




