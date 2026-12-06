#include "readerCH.h"



//  paths tiene en 0 el ejecutable, 1 el path de stations y en 2 el patha trains
//  recordar esto para cuando armamos el read




// 0: ./ejecutable
// 1: primer input
// 2: segundo input
// count=3

int main(int count, int paths[]){
    if(count != 3){
        exit(1);
        return 0;
    }
    reader_stations_CH(paths[1]);
    reader_trains_CH(paths[2]);

}

