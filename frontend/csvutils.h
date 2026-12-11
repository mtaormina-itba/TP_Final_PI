/*
* csvutils.h: 
* Autores: Martín Taormina, Francisco Waterloo
* Versión: 1.0
* Fecha: diciembre de 2026
    funcion de cortar por partes cada renglon

*/

#ifndef CSV_UTILS_H
#define CSV_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Corta la linea en campos separados por ';'. Devuelve cuantos encontro.
int split(char *renglon, char *campos[], int max);

#endif