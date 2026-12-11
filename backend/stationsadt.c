/*
 * stationsadt.c: TAD que guarda las estaciones y acumula los datos de las
 * queries 1, 2 y 3. Realiza la ejecucion de las funciones definidas en el .h para el manejo de datos de los csv.
 * Autores: Martín Taormina, Francisco Waterloo
 * Versión: 1.0
 * Fecha: 11 diciembre de 2026
 */

#include <stdlib.h>
#include <string.h>
#include "stationsadt.h"

#define BLOQUE 100
#define HORAS_DIA 24

// struct para el manejo de datos de la query 3
struct most_delayed
{
    char *operador;
    char *linea;
    const char *estacion;
    char *tren;
    int dia, mes, anio, hora, min, seg; // "DD/MM/YYYY HH:MM:SS"
    long long demora;
    int fecha_operativa; // yyyymmdd, solo para desempatar
    // Demora de llegada: gana la mayor. Si es <= 0, el servicio ni compite.
    // Estación: gana el nombre menor alfabéticamente (strcmp < 0).
    // Tren: gana el identificador menor alfabéticamente (strcmp < 0).
    // Fecha operativa: gana la más reciente, o sea, la mayor.
};

// struct de las estaciones donde se guarda en el heap
// luego se libera
struct station
{
    size_t id;
    char *name;
    char *area;
    long long arrival_delay;
    long long departure_delay;
    size_t services;
};

// contador de los delays para query 2
struct delays_count
{
    int early;
    int in_time;
    int late;
};

// struct para query 2, con un vector de 24 elementos para cada hora
struct areas
{
    char *nombre_area;
    struct delays_count *horas; // horas[24]
    struct areas *next;
};

typedef struct areas *lista_areas;

// un vector ordenado a partir de la id ya que el tren solo tiene la id, la menor id en 0,
// la siguiente menor en 1 etc etc luego de ser sorteado
// ordena el vector con id por qsort para guardar los datos, luego los ordena alfabeticamente para hacer el q1
struct stationCDT
{
    struct station *stations;
    struct most_delayed *q3;
    size_t q3_count;
    size_t q3_capacity;
    size_t q3_iterator;
    lista_areas areas;
    lista_areas q2_iterator;
    int q2_hora;
    size_t indexq1_iterator;
    size_t count;       // estaciones cargadas
    size_t capacity;    // lugares reservados
    int sorted_by_id;   // ordenado por id
    int sorted_by_name; // si esta ordenado por nombre
};

// crea nueva estacion
stationADT new_station(void)
{

    return calloc(1, sizeof(struct stationCDT));
}

// agrega un area de manera recursiva
static lista_areas add_area_rec(lista_areas areas, const char *area_name, int *ok)
{

    int c = 0;
    if (areas != NULL)
    {
        c = strcmp(areas->nombre_area, area_name);
    }
    if (areas == NULL || c > 0)
    {
        lista_areas aux = calloc(1, sizeof(struct areas));
        if (aux == NULL)
        {
            return areas;
        }
        aux->nombre_area = strdup(area_name);
        aux->horas = calloc(HORAS_DIA, sizeof(struct delays_count));
        if (aux->horas == NULL || aux->nombre_area == NULL)
        {
            free(aux->horas);
            free(aux->nombre_area);
            free(aux);
            return areas;
        }
        *ok = 1;
        aux->next = areas;
        return aux;
    }
    if (c == 0)
    {
        *ok = 1;
        return areas;
    }
    areas->next = add_area_rec(areas->next, area_name, ok);
    return areas;
}

// agrega una estacion, la envia add_rec
int add_station(stationADT station, size_t id, const char *name, const char *area)
{

    if (station == NULL || name == NULL || area == NULL)
    {

        return 0;
    }
    if (station->count == station->capacity)
    {

        struct station *aux = realloc(station->stations, (station->capacity + BLOQUE) * sizeof(struct station));
        if (aux == NULL)
        {

            return 0;
        }
        station->stations = aux;
        station->capacity += BLOQUE;
    }

    char *name_copy = strdup(name);
    char *area_copy = strdup(area);
    if (name_copy == NULL || area_copy == NULL)
    {

        free(name_copy);
        free(area_copy);
        return 0;
    }

    struct station *new = &station->stations[station->count];
    new->id = id;
    new->name = name_copy;
    new->area = area_copy;
    new->arrival_delay = 0;
    new->departure_delay = 0;
    new->services = 0;
    int ok = 0;
    station->areas = add_area_rec(station->areas, area, &ok);
    if (!ok)
    {

        free(name_copy);
        free(area_copy);
        return 0;
    }
    station->count++;
    station->sorted_by_id = 0;
    station->sorted_by_name = 0;
    return 1;
}

// libera recursivamente
static void free_rec(lista_areas area)
{

    if (area == NULL)
    {

        return;
    }
    free_rec(area->next);
    free(area->horas);
    free(area->nombre_area);
    free(area);
}

// libera la estacion
void free_station(stationADT station)
{

    if (station == NULL)
    {

        return;
    }
    for (size_t i = 0; i < station->count; i++)
    {

        free(station->stations[i].area);
        free(station->stations[i].name);
    }
    free_rec(station->areas);
    free(station->stations);
    for (size_t i = 0; i < station->q3_count; i++)
    {

        free(station->q3[i].operador);
        free(station->q3[i].linea);
        free(station->q3[i].tren);
    }
    free(station->q3);
    free(station);
}

// funcion compare para qsort y bsearch
static int compare_by_id(const void *a, const void *b)
{

    const struct station *s1 = a, *s2 = b;
    if (s1->id > s2->id)
    {
        return 1;
    }
    if (s1->id < s2->id)
    {
        return -1;
    }
    return 0;
}

// sorts the stations by id
static void sorter(stationADT station)
{

    if (station->count > 0)
    {

        qsort(station->stations, station->count, sizeof(struct station), compare_by_id);
    }
    station->sorted_by_id = 1;
    station->sorted_by_name = 0;
}

// agrega los delays de query 2 de manera recursiva
static void add_delays_q2_rec(lista_areas area, const char *nombre_area, long long arrival_delay, int hora)
{

    int c = 0;
    if (area == NULL || (c = strcmp(area->nombre_area, nombre_area)) > 0)
    {

        return;
    }
    if (c == 0)
    {
        if (arrival_delay < 0)
        {
            area->horas[hora].early++;
        }
        else if (arrival_delay == 0)
        {
            area->horas[hora].in_time++;
        }
        else
        {
            area->horas[hora].late++;
        }
        return;
    }
    add_delays_q2_rec(area->next, nombre_area, arrival_delay, hora);
}

// agrega los delays para query 1, sumando los segundos y query 2 para el add_delays_q2_rec
int add_delays(stationADT station, size_t id, long long arrival_delay, long long departure_delay, int hora)
{

    if (station == NULL || station->count == 0 || (hora < 0 || hora >= HORAS_DIA))
    {

        return 0;
    }
    if (!station->sorted_by_id)
    {

        sorter(station);
    }
    struct station key;
    key.id = id;
    struct station *aux;
    aux = bsearch(&key, station->stations, station->count, sizeof(struct station), compare_by_id);
    if (aux == NULL)
    {

        return 0;
    }
    aux->arrival_delay += arrival_delay;
    aux->departure_delay += departure_delay;
    aux->services++;

    add_delays_q2_rec(station->areas, aux->area, arrival_delay, hora);
    return 1;
}

// compara por nombre los strings a, b
static int compare_by_name(const void *a, const void *b)
{
    const struct station *s1 = a, *s2 = b;
    return strcmp(s1->name, s2->name);
}

// skip services if they have 0 services
static void skip_services_0(stationADT station)
{
    while (station->indexq1_iterator < station->count && station->stations[station->indexq1_iterator].services == 0)
    {
        station->indexq1_iterator += 1;
    }
}

// para iniciar iterador de q1 el cual se recorrera alfabeticamente
void to_begin_q1(stationADT station)
{
    if (station == NULL)
    {
        return;
    }
    if (station->count > 0)
    {
        qsort(station->stations, station->count, sizeof(struct station), compare_by_name);
    }

    station->sorted_by_id = 0;
    station->sorted_by_name = 1;
    station->indexq1_iterator = 0;
    skip_services_0(station);
}

// si hay siguiente de q1
int has_next_q1(stationADT station)
{

    return station != NULL && station->indexq1_iterator < station->count;
}

// siguiente de q1 y skippea las estaciones con servicios 0
struct q1_row next_q1(stationADT station)
{

    if (!has_next_q1(station))
    {
        struct q1_row row = {0};
        return row;
    }

    struct station *current = &station->stations[station->indexq1_iterator++];
    struct q1_row row = {
        .name = current->name,
        .area = current->area,
        .arrival_delay = current->arrival_delay,
        .departure_delay = current->departure_delay};
    skip_services_0(station);
    return row;
}

// iniciar iterador de q2
void to_begin_q2(stationADT station)
{
    if (station == NULL)
    {
        return;
    }
    station->q2_iterator = station->areas;
    station->q2_hora = 0;
}

// si hay siguiente de q2
int has_next_q2(stationADT station)
{
    return station != NULL && station->q2_iterator != NULL;
}

// siguiente de q2
struct q2_row next_q2(stationADT station)
{
    if (!has_next_q2(station))
    {
        struct q2_row row = {0};
        return row;
    }
    lista_areas current = station->q2_iterator;
    int h = station->q2_hora;
    struct q2_row row = {
        .area = current->nombre_area,
        .hora = h,
        .early = current->horas[h].early,
        .in_time = current->horas[h].in_time,
        .late = current->horas[h].late};
    station->q2_hora++;
    if (station->q2_hora == HORAS_DIA)
    {
        station->q2_iterator = current->next;
        station->q2_hora = 0;
    }
    return row;
}

// Devuelve la posición del par, o donde habría que insertarlo
static size_t find_q3(const struct most_delayed *v, size_t n, const char *op, const char *li, int *found)
{

    size_t lo = 0, hi = n;
    while (lo < hi)
    {
        size_t mid = lo + (hi - lo) / 2;
        int c = strcmp(v[mid].operador, op);
        if (c == 0)
        {
            c = strcmp(v[mid].linea, li);
        }
        if (c == 0)
        {
            *found = 1;
            return mid;
        }
        if (c < 0)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }

    *found = 0;
    return lo;
}

// 1 si el candidato le gana al actual
static int beats(const struct most_delayed *current, long long demora, const char *estacion, const char *tren, int fecha_op)
{
    if (demora != current->demora)
    {
        return demora > current->demora;
    }
    int c = strcmp(estacion, current->estacion);
    if (c != 0)
    {
        return c < 0;
    }
    c = strcmp(tren, current->tren);
    if (c != 0)
    {
        return c < 0;
    }
    return fecha_op > current->fecha_operativa;
}

// actualiza el que aparece en q3 como mayor delay
static int update_q3(stationADT station, const struct service_q3 *s, const char *estacion)
{
    int found = 0;
    size_t pos = find_q3(station->q3, station->q3_count, s->operador, s->linea, &found);
    if (found)
    {
        if (!beats(&station->q3[pos], s->arrival_delay, estacion, s->tren, s->fecha_operativa))
        {
            return 1;
        }
        char *aux = strdup(s->tren);
        if (aux == NULL)
        {
            return 0;
        }
        free(station->q3[pos].tren);
        station->q3[pos].tren = aux;
        station->q3[pos].demora = s->arrival_delay;
        station->q3[pos].anio = s->anio;
        station->q3[pos].mes = s->mes;
        station->q3[pos].dia = s->dia;
        station->q3[pos].hora = s->hora;
        station->q3[pos].min = s->min;
        station->q3[pos].seg = s->seg;
        station->q3[pos].fecha_operativa = s->fecha_operativa;
        station->q3[pos].estacion = estacion;
        return 1;
    }
    if (station->q3_count == station->q3_capacity)
    {
        struct most_delayed *aux = realloc(station->q3, (station->q3_capacity + BLOQUE) * sizeof(struct most_delayed));
        if (aux == NULL)
        {
            return 0;
        }
        station->q3 = aux;
        station->q3_capacity += BLOQUE;
    }

    char *op = strdup(s->operador);
    char *li = strdup(s->linea);
    char *tr = strdup(s->tren);
    if (op == NULL || li == NULL || tr == NULL)
    {
        free(op);
        free(li);
        free(tr);
        return 0;
    }
    for (size_t i = station->q3_count; i > pos; i--)
    {
        station->q3[i] = station->q3[i - 1];
    }
    struct most_delayed *new = &station->q3[pos];
    new->operador = op;
    new->linea = li;
    new->tren = tr;
    new->estacion = estacion;
    new->demora = s->arrival_delay;
    new->fecha_operativa = s->fecha_operativa;
    new->dia = s->dia;
    new->mes = s->mes;
    new->anio = s->anio;
    new->hora = s->hora;
    new->min = s->min;
    new->seg = s->seg;
    station->q3_count++;
    return 1;
}

// agrega un servicio de q3
int add_service_q3(stationADT station, const struct service_q3 *service)
{
    if (station == NULL || station->count == 0)
    {
        return 0;
    }
    if (service->arrival_delay <= 0)
    {
        return 1;
    }
    if (!station->sorted_by_id)
    {
        sorter(station);
    }
    struct station key;
    key.id = service->station_id;
    struct station *aux;
    aux = bsearch(&key, station->stations, station->count, sizeof(struct station), compare_by_id);
    if (aux == NULL)
    {
        return 0;
    }
    if (!update_q3(station, service, aux->name))
    {
        return -1;
    }
    return 1;
}

// inicia iterador de q3
void to_begin_q3(stationADT station)
{
    if (station == NULL)
    {
        return;
    }
    station->q3_iterator = 0;
}

// si hay siguiente de q3
int has_next_q3(stationADT station)
{
    return station != NULL && station->q3_iterator < station->q3_count;
}

// siguiente de q3 y avanza
struct q3_row next_q3(stationADT station)
{
    if (!has_next_q3(station))
    {
        struct q3_row row = {0};
        return row;
    }
    struct most_delayed *current = &station->q3[station->q3_iterator++];
    struct q3_row row = {
        .operador = current->operador,
        .linea = current->linea,
        .estacion = current->estacion,
        .tren = current->tren,
        .dia = current->dia,
        .mes = current->mes,
        .anio = current->anio,
        .hora = current->hora,
        .min = current->min,
        .seg = current->seg,
        .demora = current->demora};
    return row;
}