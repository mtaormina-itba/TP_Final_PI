#include "readerCH.h"



//ver si esto debe ser un tad tmb
//expandir esta funcion para todos los csv, armo la base
void reader_stations_CH(const char * path){
    FILE * file=fopen(path , "r"); //este file debe ser por cada 
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){

        int id_estacion             = atoi(strtok(renglon, ";"));
        char nombre_estacion[31];
        strcpy(nombre_estacion, (NULL, ";"));
        char canton[23];
        strcpy(canton, strtok(NULL, ";"));
        double latitud              = atof(strtok(NULL, ";"));
        double longitud             = atof(strtok(NULL, ";"));

    }
}

void reader_trains_CH(const char * path){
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
        double linea[8];
        strcpy(linea, strtok(NULL, ";"));
        char llegada_prevista[20];
        strcpy(llegada_prevista, strtok(NULL, ";")); 
        char salida_prevista[20];
        strcpy(salida_prevista, strtok(NULL, ";"));
        int demora_llegada_s        = atoi(strtok(NULL, ";")); // negativo si llega antes
        int demora_salida_s         = atoi(strtok(NULL, ";")); // negativo si sale antes

    }

}

   

