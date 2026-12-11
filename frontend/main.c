/*
* main.c: el main del programa, los ifdef son para definir que pais se desea utilizar
* envia los datos que se deben enviar a el stationsADT
* Autores: Martín Taormina, Francisco Waterloo
* Versión: 1.0
* Fecha: diciembre de 2026
*/

#if defined(BE) && defined(CH)
#error "Definir solo uno: -D BE o -D CH"
#elif !defined(BE) && !defined(CH)
#error "Falta definir el pais: compilar con -D BE o -D CH"
#endif

#include <stdio.h>
#include <stdlib.h>
#include "htmlTable.h"

#if defined(BE)
#include "readerbe.h"
#define READ_STATIONS reader_stations_BE
#define READ_TRAINS reader_trains_BE

#else
#include "readerch.h"
#define READ_STATIONS reader_stations_CH
#define READ_TRAINS reader_trains_CH
#endif

// Abre el CSV y escribe el header. Si algo falla, cierra la tabla y devuelve NULL.
static FILE *open_query(const char *csv_name, const char *header, htmlTable table)
{
    if (table == NULL)
    {
        return NULL;
    }
    FILE *file = fopen(csv_name, "w");
    if (file == NULL)
    {
        closeHTMLTable(table);
        return NULL;
    }
    fprintf(file, "%s\n", header);
    return file;
}

// cierra la creacion de archivo csv de su respectivo query
static void close_query(FILE *file, htmlTable table)
{

    closeHTMLTable(table);
    fclose(file);
}

// escribe los datos de query 1 en html y csv
static int write_query_1(stationADT station)
{

    htmlTable table = newTable("query1.html", 4, "estacion", "area", "demora_llegada", "demora_salida");
    FILE *file = open_query("query1.csv", "estacion;area;demora_llegada;demora_salida", table);
    if (file == NULL)
    {
        return 0;
    }

    to_begin_q1(station);
    while (has_next_q1(station))
    {
        struct q1_row row = next_q1(station);
        char arrival[24], departure[24];
        snprintf(arrival, sizeof(arrival), "%lld", row.arrival_delay);
        snprintf(departure, sizeof(departure), "%lld", row.departure_delay);
        fprintf(file, "%s;%s;%s;%s\n", row.name, row.area, arrival, departure);
        addHTMLRow(table, row.name, row.area, arrival, departure);
    }

    close_query(file, table);
    return 1;
}

// escribe los datos de query 2 en csv y html
static int write_query_2(stationADT station)
{

    htmlTable table = newTable("query2.html", 5, "area", "hora", "adelantadas", "puntuales", "demoradas");
    FILE *file = open_query("query2.csv", "area;hora;adelantadas;puntuales;demoradas", table);
    if (file == NULL)
    {
        return 0;
    }
    to_begin_q2(station);
    while (has_next_q2(station))
    {
        struct q2_row row = next_q2(station);
        char hora[12], early[12], in_time[12], late[12];
        snprintf(hora, sizeof(hora), "%d", row.hora);
        snprintf(early, sizeof(early), "%d", row.early);
        snprintf(in_time, sizeof(in_time), "%d", row.in_time);
        snprintf(late, sizeof(late), "%d", row.late);
        fprintf(file, "%s;%s;%s;%s;%s\n", row.area, hora, early, in_time, late);
        addHTMLRow(table, row.area, hora, early, in_time, late);
    }

    close_query(file, table);
    return 1;
}

// escrube los datos de query 3 en su csv y html
static int write_query_3(stationADT station)
{
    htmlTable table = newTable("query3.html", 6, "operador", "linea", "estacion", "tren", "llegada", "demora_llegada");
    FILE *file = open_query("query3.csv", "operador;linea;estacion;tren;llegada;demora_llegada", table);
    if (file == NULL)
    {
        return 0;
    }
    to_begin_q3(station);
    while (has_next_q3(station))
    {
        struct q3_row row = next_q3(station);
        char llegada[24], demora[24];
        snprintf(llegada, sizeof(llegada), "%02d/%02d/%04d %02d:%02d:%02d",
                 row.dia, row.mes, row.anio, row.hora, row.min, row.seg);
        snprintf(demora, sizeof(demora), "%lld", row.demora);
        fprintf(file, "%s;%s;%s;%s;%s;%s\n", row.operador, row.linea, row.estacion, row.tren, llegada, demora);
        addHTMLRow(table, row.operador, row.linea, row.estacion, row.tren, llegada, demora);
    }
    close_query(file, table);
    return 1;
}

// el main que decide cuales son los archivos a usar y envia los datos
int main(int count, char *paths[])
{
    if (count != 3)
    {
        fprintf(stderr, "Error: Metodo de uso: ejecutable estaciones.csv trenes.csv\n");
        return 1;
    }

    stationADT station = new_station();
    if (station == NULL)
    {
        fprintf(stderr, "Error: No hay memoria\n");
        return 1;
    }

    int ok = READ_STATIONS(paths[1], station) && READ_TRAINS(paths[2], station);
    if (!ok)
    {
        fprintf(stderr, "Error: No se pudieron procesar los archivos\n");
    }

    if (ok)
    {
        ok = write_query_1(station);
        if (!ok)
        {
            fprintf(stderr, "Error: No se pudo procesar el query 1\n");
        }
    }
    if (ok)
    {
        ok = write_query_2(station);
        if (!ok)
        {
            fprintf(stderr, "Error: No se pudo procesar el query 2\n");
        }
    }
    if (ok)
    {
        ok = write_query_3(station);
        if (!ok)
        {
            fprintf(stderr, "Error: No se pudo procesar el query 3\n");
        }
    }

    free_station(station);
    return !ok;
}
