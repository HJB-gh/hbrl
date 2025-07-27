/*This file contains the main loop of the game:
0 - allocate map buffer.
1 - initialize first level map.
2 - place player (@) in a sensible position.
3 - print any messages.
4 - get player input, on exit - goto 7.
5 - run game (do moves for everything on the map, log messages if they're
    relevant.
6 - goto 3.
7 - clean up and shut down, if possible.
*/
/*TODO:
  research double free.
  work on 'rendering'.
  work on ingesting player input + player character.
  work on doors.
  implement some other generation algos.
  apply 'DRY' principle
*/
#include <stdio.h>
#include <stdlib.h>
#include "map/map.h"
#include "io/input.h"
#include "io/display.h"
int main(void){
    printf("main started\n");
    //do this bit backwards kind of.
    //cell cells[MAP_Y_SIZE][MAP_X_SIZE] = {{(cell)0}};//these are defined in map/map.h
  
    //what is this doing in the main function?
    map* gameMapPtr = allocmap(MAP_X_SIZE, MAP_Y_SIZE);
    printf("width: %d\n", gameMapPtr->w);
    //init_map(gameMap);
    //1
    #ifdef DEBUG_FLAG
    /*
    for(int i = 0; i < MAP_Y_SIZE; i++)
    {
        for(int k = 0; k < MAP_X_SIZE; k++)
        {
            printf("%d", gameMap[i][k]);
        }
        printf("/n");
    }*/

    #endif
    genterrain(gameMapPtr);
    freemap(gameMapPtr);
    //2
    //3,4,5,6
    //7 
}
