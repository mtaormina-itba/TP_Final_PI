#include "readerBE.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// "10APR2024" -> dia, mes, anio. Devuelve 0 si el mes no es valido.
static int parse_date_BE(const char * s, int * dia, int * mes, int * anio){
    const char * meses = "JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC";
    *dia = atoi(s);
    *anio = atoi(s + 5);
    for(int i = 0; i < 12; i++){
        if(strncmp(s + 2, meses + 3 * i, 3) == 0){
            *mes = i + 1;
            return 1;
        }
    }
    return 0;
}

#define CAMPOS_BE 11

int reader_trains_BE(const char * path, stationADT station){
    FILE * file = fopen(path, "r");
    if(file == NULL){
        return 0;
    }
    char renglon[512];
    fgets(renglon, sizeof(renglon), file);   // descarta el encabezado
    while(fgets(renglon, sizeof(renglon), file) != NULL){
        char * campos[CAMPOS_BE];
        int n = 0;
        char * tok = strtok(renglon, ";\n");
        while(tok != NULL && n < CAMPOS_BE){
            campos[n++] = tok;
            tok = strtok(NULL, ";\n");
        }
        if(n != CAMPOS_BE){
            continue;                        // linea rota: se ignora
        }
        int d_op, m_op, a_op, dia, mes, anio, hora, min, seg;
        if(!parse_date_BE(campos[0], &d_op, &m_op, &a_op) ||
           !parse_date_BE(campos[5], &dia, &mes, &anio) ||
           sscanf(campos[6], "%d:%d:%d", &hora, &min, &seg) != 3){
            continue;
        }
        size_t id_estacion = strtoul(campos[4], NULL, 10);
        long long demora_llegada = strtoll(campos[9], NULL, 10);
        long long demora_salida = strtoll(campos[10], NULL, 10);

        add_delays(station, id_estacion, demora_llegada, demora_salida, hora);

        struct service_q3 s = {
            .station_id = id_estacion,
            .operador = campos[2],
            .linea = campos[3],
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