/*This file contains the main loop of the game:
0 - allocate map buffer.
1 - initialize first level map.
2 - place player (@) in a sensible position.
3 - print any messages.
4 - get player input.
5 - run game (do moves for everything on the map, log messages if they're
    relevant.
6 - goto 3.
*/
#include <stdio.h>
#include <stdlib.h>
#include "map/map.h"
#define MAP_X_SIZE 256
#define MAP_Y_SIZE 256

int main(){
    printf("hello world\n");
    //0
    cell* map =  malloc(sizeof(cell) * MAP_X_SIZE * MAP_Y_SIZE);
    cell** map_addr = &map;
    //1
    generate_map(map_addr);//abuse side effects
}
