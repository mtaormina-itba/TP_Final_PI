
//seguro estan re mal todos los tads, pero para tener los datos que deben
 contener en general lo dejo asi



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
