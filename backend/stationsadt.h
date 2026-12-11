/*
 * stationsadt.h: Sostiene las declaraciones de las funciones principales de stationsadt.c
 * Autores: Martín Taormina, Francisco Waterloo
 * Versión: 1.0
 * Fecha: diciembre de 2026
 */

#ifndef TRAIN_DELAYS_ADT_H
#define TRAIN_DELAYS_ADT_H

#include <stdlib.h>

struct q1_row
{
    const char *name;
    const char *area;
    long long arrival_delay;
    long long departure_delay;
};

struct q2_row
{
    const char *area;
    int hora;
    int early;
    int in_time;
    int late;
};

struct q3_row
{
    const char *operador;
    const char *linea;
    const char *estacion;
    const char *tren;
    int dia, mes, anio, hora, min, seg; // "DD/MM/YYYY HH:MM:SS"
    long long demora;
};

struct service_q3
{
    size_t station_id;
    const char *operador;
    const char *linea;
    const char *tren;
    long long arrival_delay;
    int hora;
    int fecha_operativa;          // aaaammdd
    int dia, mes, anio, min, seg; // llegada prevista (la hora va en `hora`)
};

// Tipo opaco: el front solo maneja el puntero, no ve los campos
typedef struct stationCDT *stationADT;

// Crea un TAD vacío. Devuelve NULL si no hay memoria.
stationADT new_station(void);

// Agrega una estación (copia name y area).
// Devuelve 1 si la agregó, 0 si falló (memoria o parámetros NULL).
int add_station(stationADT station, size_t id, const char *name, const char *area);

// Suma las demoras de un viaje a la estación con ese id.
// Devuelve 1 si la estación existe, 0 si no (el viaje se ignora).
int add_delays(stationADT station, size_t id, long long arrival_delay, long long departure_delay, int hora);

// Libera todo. Acepta NULL.
void free_station(stationADT station);

// para iniciar iterador de q1 el cual se recorrera alfabeticamente
void to_begin_q1(stationADT station);

// Devuelve 1 si quedan filas, 0 si no
int has_next_q1(stationADT station);

// Devuelve la fila actual y avanza y skippea las estaciones con 0 servicios, devuelve {0} si has_next==0
struct q1_row next_q1(stationADT station);

// Se posiciona en la primera área (orden alfabético), hora 0
void to_begin_q2(stationADT station);

// 1 si quedan filas, 0 si no
int has_next_q2(stationADT station);

// Devuelve (área, hora) actual y avanza; 24 filas por área. Sin filas: devuelve {0}
struct q2_row next_q2(stationADT station);

// Registra el servicio para la query 3.
// Devuelve 1 si lo procesó, 0 si la estación no existe, -1 si no hay memoria.
int add_service_q3(stationADT station, const struct service_q3 *service);

// Se posiciona en la primera fila (orden operador, luego línea)
void to_begin_q3(stationADT station);

// 1 si quedan filas, 0 si no
int has_next_q3(stationADT station);

// Devuelve la fila actual y avanza. Sin filas: devuelve {0}
struct q3_row next_q3(stationADT station);

#endif