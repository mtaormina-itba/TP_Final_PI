#include "readerCH.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAMPOS_EST_CH 5
#define CAMPOS_CH 9

// Corta la linea en campos separados por ';'. Devuelve cuantos encontro.
static int split(char * renglon, char * campos[], int max){
    int n = 0;
    char * tok = strtok(renglon, ";\r\n");
    while(tok != NULL && n < max){
        campos[n++] = tok;
        tok = strtok(NULL, ";\r\n");
    }
    return n;
}

int reader_stations_CH(const char * path, stationADT station){
    FILE * file = fopen(path, "r");
    if(file == NULL){
        return 0;
    }
    char renglon[512];
    fgets(renglon, sizeof(renglon), file);   // descarta el encabezado
    int ok = 1;
    while(ok && fgets(renglon, sizeof(renglon), file) != NULL){
        char * campos[CAMPOS_EST_CH];
        if(split(renglon, campos, CAMPOS_EST_CH) != CAMPOS_EST_CH){
            continue;                        // linea rota: se ignora
        }
        size_t id_estacion = strtoul(campos[0], NULL, 10);
        ok = add_station(station, id_estacion, campos[1], campos[2]);
    }
    fclose(file);
    return ok;
}

int reader_trains_CH(const char * path, stationADT station){
    FILE * file = fopen(path, "r");
    if(file == NULL){
        return 0;
    }
    char renglon[512];
    fgets(renglon, sizeof(renglon), file);   // descarta el encabezado
    while(fgets(renglon, sizeof(renglon), file) != NULL){
        char * campos[CAMPOS_CH];
        if(split(renglon, campos, CAMPOS_CH) != CAMPOS_CH){
            continue;
        }
        int d_op, m_op, a_op, dia, mes, anio, hora, min, seg;
        if(sscanf(campos[0], "%d-%d-%d", &a_op, &m_op, &d_op) != 3 ||
           sscanf(campos[5], "%d-%d-%d %d:%d:%d", &anio, &mes, &dia, &hora, &min, &seg) != 6){
            continue;
        }
        size_t id_estacion = strtoul(campos[2], NULL, 10);
        long long demora_llegada = strtoll(campos[7], NULL, 10);
        long long demora_salida = strtoll(campos[8], NULL, 10);

        add_delays(station, id_estacion, demora_llegada, demora_salida, hora);

        struct service_q3 s = {
            .station_id = id_estacion,
            .operador = campos[3],
            .linea = campos[4],
            .tren = campos[1],
            .arrival_delay = demora_llegada,
            .fecha_operativa = a_op * 10000 + m_op * 100 + d_op,
            .dia = dia, .mes = mes, .anio = anio,
            .hora = hora, .min = min, .seg = seg
        };
        if(add_service_q3(station, &s) < 0){
            fclose(file);
            return 0;
        }
    }
    fclose(file);
    return 1;
}