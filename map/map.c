#include "map.h"
#include "../debug.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WALL 1

//state setup funcs
void init_map(cell cells[MAP_Y_SIZE][MAP_X_SIZE])
{   
    #ifdef DEBUG_FLAG
    printf("init_map invoked\n"); 
    #endif
    //initialize all cells to 1.
    //a for loop in a for loop, jesus christ how horrifying
    for(int i = 0; i < MAP_Y_SIZE; i++)
    {
        #ifdef DEBUG_FLAG
        //printf("looping, i=%d\n", i);
        #endif
        for(int k = 0; k < MAP_X_SIZE; k++)
        {
            #ifdef DEBUG_FLAG
            //printf("looping, k=%d\n", k);
            #endif
            cells[i][k] = (cell)WALL; /*set cell to "wall"*/
        }
    }
    return;
}
 
/*needs to have a generation algorithm argument*/
int gen_terrain(map gameMap, int y, int x)//y and x will replace X,Y SIZE defs
{
    printf("you've invoked generate_map\n");
    //drunkards walk for now.
    if (y <= 0 || x <= 0)
    {
        return -1;//lol dumbass
    }
    /*use this to ensure that we visit a third of the map at least once*/
    int limit = MAP_Y_SIZE * MAP_X_SIZE / 3;
    int c = 0;
    int xi, yi;
    //int i = fread(fopen("/dev/random", "r"));
    /*if (i == 0)
    {
        printf("problem reading /dev/random");
    }*/
    srand(time(NULL));
    int i = 0;
    //find starting position
    xi = rand() % MAP_X_SIZE;
    yi = rand() % MAP_Y_SIZE; 
    //assumes cells are initially set to WALL 
    #ifdef DEBUG_FLAG
    printf("prepare to walk!\n");
    #endif
    while (c < limit)
    {
        for(int i = 0; i < MAP_Y_SIZE; i++)
        {
            for(int k = 0; k < MAP_X_SIZE; k++)
            {
                printf("%d", gameMap[i][k]); /*set cell to "wall"*/
            }
            printf("\n");
        }
        #ifdef DEBUG_FLAG
        printf("xi: %d, yi: %d\n", xi, yi);
        #endif
        if(gameMap[yi][xi] == WALL)
        {
            #ifdef DEBUG_FLAG
            printf("setting xi: %d, yi: %d\n", xi, yi);
            #endif
            c++;
            gameMap[yi][xi] = FLOOR;
        }
        i = (rand() % 3) - 1;
        if (yi + i < MAP_Y_SIZE-1 && yi + i > 0) yi+=i;
        i = (rand() % 3) - 1;
        if (xi + i < MAP_X_SIZE-1 && xi + i > 0) xi+=i; 
    }
    #ifdef DEBUG_FLAG
    printf("generate map finished\n"); 
    #endif
    return 0; 
}
