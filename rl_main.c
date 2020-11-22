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
#include <stdio.h>
#include <stdlib.h>
#include "map/map.h"
#include "io/input.h"
#include "io/display.h"
int main(void){
    printf("main started\n");
    //0
    //do this bit backwards kind of.
    //cell cells[MAP_Y_SIZE][MAP_X_SIZE] = {{(cell)0}};//these are defined in map/map.h

    map gameMap = {{(cell)WALL}};
    init_map(gameMap);
    //1
    #ifdef DEBUG_FLAG
    for(int i = 0; i < MAP_Y_SIZE; i++)
    {
        for(int k = 0; k < MAP_X_SIZE; k++)
        {
            printf("%d", gameMap[i][k]); /*set cell to "wall"*/
        }
        printf("/n");
    }

    #endif
    gen_terrain(gameMap, MAP_Y_SIZE, MAP_X_SIZE);//abuse side effects, needs a function arg
    //2
    //3,4,5,6
    //7 
}
