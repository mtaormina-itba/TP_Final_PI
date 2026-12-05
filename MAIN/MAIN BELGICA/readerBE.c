#include "readerBE.h"




//ver si esto debe ser un tad tmb
//expandir esta funcion para todos los csv, armo la base
void reader_stations_BE(const char * path){
    FILE * file=fopen(path , "r"); //este file debe ser por cada 
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){

        int id_estacion             = atoi(strtok(renglon, ";"));
        char nombre_estacion[28];    
        strcpy(nombre_estacion, strtok(NULL, ";"));
        char area[20];
        strcpy(area, strtok(NULL, ";"));
        char * geo_point            = strtok(NULL, ";");
        // aqui subdivio el area
        char identificador_area[20]; 
        strcpy(identificador_area, (area, "-"));
        char nombre_area[20];        
        strcpy(nombre_area, strtok(NULL, "-")); 
        //aqui subdivido el geo point
        double latitud              = atof(strtok(geo_point, ","));
        double longitud             = atof(strtok(NULL, ","));

    }
}

void reader_trains_BE(const char * path){
    FILE* file=fopen(path , "r"); //este file debe ser por cada 
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){
        char fecha[11];
        strcpy(fecha, strtok(renglon, ";"));
        char id_tren[29];
        strcpy(id_tren, strtok(NULL, ";"));
        int id_estacion             = atoi(strtok(NULL, ";"));
        char operador[46];
        strcpy(operador, strtok(NULL, ";"));
        char linea[8];
        strcpy(linea, strtok(NULL, ";"));
        char llegada_prevista[19]; 
        strcpy(llegada_prevista, strtok(NULL, ";")); 
        char salida_prevista[19];
        strcpy(salida_prevista, strtok(NULL, ";"));
        int demora_llegada_s        = atoi(strtok(NULL, ";")); // negativo si llega antes
        int demora_salida_s         = atoi(strtok(NULL, ";")); // negativo si sale antes

    }

}

   
/*probablemente hay que re-estructurar la posicion del main
cuando se arme deben haber dos ejecutablesaber dos mains
oka investigue, deben h
*/





