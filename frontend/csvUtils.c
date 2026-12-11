#include "csvUtils.h"
//corta en partes cada renglon de los csv
int split(char * renglon, char * campos[], int max){
    int n = 0;
    char * tok = strtok(renglon, ";\r\n");
    while(tok != NULL && n < max){
        campos[n++] = tok;
        tok = strtok(NULL, ";\r\n");
    }
    return n;
}