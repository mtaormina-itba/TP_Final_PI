#include <stdio.h>
#include <stdlib.h>




//ver si esto debe ser un tad tmb
//expandir esta funcion para todos los csv, armo la base
void reader_stations_CH(const char * path){
    FILE* file=fopen(path , "r"); //este file debe ser por cada 
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){

        int id_estacion             = atoi(strtok(renglon, ";"));
        char nombre_estacion[30]    = strtok(NULL, ";");
        char canton[22]             = strtok(NULL, ";");
        double latitud              = atof(strtok(NULL, ";"));
        double longitud             = atof(strtok(NULL, ";"));

    }
}

void reader_trains_CH(const char * path){
    FILE* file=fopen(path , "r"); //este file debe ser por cada 
    char renglon[256];
    fgets(renglon, sizeof(renglon), file ); // al inicio lee el encabezado, lo descarto
    while(fgets(renglon, sizeof(renglon), file ) != NULL){
        int fecha[10]               = strtok(renglon, ";");
        char id_tren[28]            = strtok(NULL, ";");
        int id_estacion             = atoi(strtok(NULL, ";"));
        char operador[45]           = strtok(NULL, ";");
        double linea[7]             = strtok(NULL, ";");
        char llegada_prevista[19]   = strtok(NULL, ";"); 
        char salida_prevista[19]    = strtok(NULL, ";");
        int demora_llegada_s        = atoi(strtok(NULL, ";")); // negativo si llega antes
        int demora_salida_s         = atoi(strtok(NULL, ";")); // negativo si sale antes

    }

}

   
  

//  paths tiene en 0 el ejecutable, 1 el path de stations y en 2 el patha trains
//  recordar esto para cuando armamos el read
int main(int count, int paths[]){
    if(count<3){
        exit(1);
        return NULL;
    }
    reader_stations_CH(paths[1]);
      reader_trains_CH(paths[2]);


}

