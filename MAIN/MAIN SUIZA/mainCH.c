#include <stdio.h>
#include <stdlib.h>



//  paths tiene en 0 el ejecutable, 1 el path de stations y en 2 el patha trains
//  recordar esto para cuando armamos el read






int main(int count, int paths[]){
    if(count < 3){
        exit(1);
        return NULL;
    }
    reader_stations_CH(paths[1]);
      reader_trains_CH(paths[2]);


}