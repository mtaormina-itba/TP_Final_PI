#include <stdio.h>
#include <stdlib.h>
//seguro estan re mal todos los tads, pero para tener los datos que deben
//contener en general



/*
struct stationCDT{
    int id_estacion;  
    char * nombre_estacion;  
    char *area;
    char *identificador_area; 
    char * nombre_area;        
    double latitud;
    double longitud;
};

struct trainCDT{
    char * fecha;
    char id_tren[29];
    int id_estacion;
    char * operador;
    char * linea;
    char * llegada_prevista; 
    char * salida_prevista;
    int demora_llegada_s;
    int demora_salida_s;
};



*/

//el id del tren es un codigo alfanumerico, conviene utilizar una lista
// el problema es que que sucede, tengo que ahcer los sub structs

struct trains{
    char * fecha;
    char * id_tren;
    char * marca;
    char * linea;
    char * llegada_prevista;
    char * salida_prevista;
    int demora_llegada_s;
    int demora_salida_s;
    int id_estacion;
    struct trains * next;
};


struct trainCDT{
    struct trains first;
    struct trains it;
    size_t amount_of_trains;
};



struct station{
    int id_estacion;
    char * nombre_estacion;
    char * area;
    char * identificador_area; 
    char * nombre_area;        
    double latitud;
    double longitud;


    struct station * next_station;
};

typedef struct station * station_list;

// una lista ordenada alfabeticamente por a partir del nombre de la estacion
//ayudara al recorrerla al final para el output ya que debe estar alfabeticamente
struct stationCDT{
    station_list * stations;
    size_t station_count;
};
