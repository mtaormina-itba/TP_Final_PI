/*
 * readerbe.c: el reader de belgica, extrae los datos de el csv de belgica y los pasa a el tad
 * Autores: Martín Taormina, Francisco Waterloo
 * Versión: 1.0
 * Fecha: diciembre de 2026
 */

#include "readerbe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csvutils.h"

#define CAMPOS_BE 11
#define CAMPOS_EST_BE 4

// "10APR2024" -> dia, mes, anio. Devuelve 0 si el mes no es valido.
// separa la fecha en dia mes año, devuelve 0 si invalido
static int parse_date_BE(const char *s, int *dia, int *mes, int *anio)
{
    const char *meses = "JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC";
    *dia = atoi(s);
    *anio = atoi(s + 5);
    for (int i = 0; i < 12; i++)
    {
        if (strncmp(s + 2, meses + 3 * i, 3) == 0)
        {
            *mes = i + 1;
            return 1;
        }
    }
    return 0;
}

// lee las estaciones de belgica y guarda sus datos en variables para enviar al tad
int reader_stations_BE(const char *path, stationADT station)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        return 0;
    }
    char renglon[256];
    fgets(renglon, sizeof(renglon), file); // al inicio lee el encabezado, lo descarto
    int ok = 1;
    while (ok && fgets(renglon, sizeof(renglon), file) != NULL)
    {
        char *campos[CAMPOS_EST_BE];
        if (split(renglon, campos, CAMPOS_EST_BE) == CAMPOS_EST_BE)
        {
            char *guion = strchr(campos[2], '-'); // "5-Charleroi" -> "Charleroi"
            if (guion != NULL)
            {
                size_t id_estacion = strtoul(campos[0], NULL, 10);
                ok = add_station(station, id_estacion, campos[1], guion + 1);
            }
        }
    }
    fclose(file);
    return ok;
}

// lee los datos de los trenes en belgica y los envia al tad
int reader_trains_BE(const char *path, stationADT station)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        return 0;
    }
    char renglon[512];
    fgets(renglon, sizeof(renglon), file); // descarta el encabezado
    int ok = 1;
    while (ok && fgets(renglon, sizeof(renglon), file) != NULL)
    {
        char *campos[CAMPOS_BE];
        int d_op, m_op, a_op, dia, mes, anio, hora, min, seg;
        if (split(renglon, campos, CAMPOS_BE) == CAMPOS_BE && // linea rota: se ignora
            parse_date_BE(campos[0], &d_op, &m_op, &a_op) &&
            parse_date_BE(campos[5], &dia, &mes, &anio) &&
            sscanf(campos[6], "%d:%d:%d", &hora, &min, &seg) == 3)
        {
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
                .dia = dia,
                .mes = mes,
                .anio = anio,
                .hora = hora,
                .min = min,
                .seg = seg};
            ok = add_service_q3(station, &s) >= 0;
        }
    }
    fclose(file);
    return ok;
}