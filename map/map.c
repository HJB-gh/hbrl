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
    /*use this to ensure that we visit some portion of the map at least once*/
    int limit = MAP_Y_SIZE * MAP_X_SIZE / 2;
    int c = 0;
    int xi, yi;
    //int i = fread(fopen("/dev/random", "r"));
    /*if (i == 0)
    {
        printf("problem reading /dev/random");
    }*/
    srand(time(NULL)); //I will eventually need a better solution for rng
    int i = 0;
    int d = 0; //d for delta, used for changing positions
    //find starting position
    xi = rand() % MAP_X_SIZE;
    yi = rand() % MAP_Y_SIZE; 
    //assumes cells are initially set to WALL 
    #ifdef DEBUG_FLAG
    //printf("prepare to walk!\n");
    #endif
    while (c < limit)
    {
        if(gameMap[yi][xi] == WALL)
        {
            #ifdef DEBUG_FLAG
            //printf("setting xi: %d, yi: %d\n", xi, yi);
            #endif
            c++;
            gameMap[yi][xi] = FLOOR;
        }
        i = (rand() % 4) - 1;
        (i == 2) ? d=d : (d=i);
        if (yi + d < MAP_Y_SIZE-1 && yi + d > 0) yi+=d;
        i = (rand() % 4) - 1;
        (i == 2) ? d=d : (d=i);
        if (xi + d < MAP_X_SIZE-1 && xi + d > 0) xi+=d; 

        #ifdef DEBUG_FLAG
        for(int i = 0; i < MAP_Y_SIZE; i++)
        {
            for(int k = 0; k < MAP_X_SIZE; k++)
            {
                if(gameMap[i][k] == WALL)
                {
                    printf("\u2588");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("xi: %d, yi: %d\n", xi, yi);
        if(c < limit)
        {
            printf("\x1b[%dA", MAP_Y_SIZE+1);
            printf("\x1b[%dD", MAP_X_SIZE);
        }
        #endif
    }
    #ifdef DEBUG_FLAG
    printf("generate map finished\n"); 
    #endif
    return 0; 
}
