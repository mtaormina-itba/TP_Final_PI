/*
* csvutils.c: 
* Autores: Martín Taormina, Francisco Waterloo
* Versión: 1.0
* Fecha: diciembre de 2026

funcion de cortar por partes cada renglon
*/

#include "csvutils.h"

// corta en partes cada renglon de los csv
int split(char *renglon, char *campos[], int max)
{
    int n = 0;
    char *tok = strtok(renglon, ";\r\n");
    while (tok != NULL && n < max)
    {
        campos[n++] = tok;
        tok = strtok(NULL, ";\r\n");
    }
    return n;
}