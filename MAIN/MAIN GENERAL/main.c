#if defined(BE) && defined(CH)
    #error "Definir solo uno: -DBE o -DCH"
#elif !defined(BE) && !defined(CH)
    #error "Falta definir el pais: compilar con -DBE o -DCH"
#endif

#if defined (BE)
    #include "readerBE.h"

#else
    #include "readerCH.h"
#endif

//  paths tiene en 0 el ejecutable, 1 el path de stations, 2 el path a trains,
//  3 inicio de años, 4 fin de años
//  recordar esto para cuando armamos el read
int main(int count, char * paths[]){
    if(count < 3 || count > 5){
        exit(1);
    }

    #if defined (BE)
        reader_stations_BE(paths[1]);
        reader_trains_BE(paths[2]);

    #else
        reader_stations_CH(paths[1]);
        reader_trains_CH(paths[2]);
    #endif

}
