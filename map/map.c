#include "map.h"
#include "../debug.h"
#include <stdio.h>
#include <stdlib.h>

//state setup funcs
map init_map(cell cells[MAP_Y_SIZE][MAP_X_SIZE])
{   
    #if DEBUG_FLAG
    printf("init_map invoked\n"); 
    #endif
    //initialize all cells to 1.
    //a for loop in a for loop, jesus christ how horrifying
    for(int i = 0; i < MAP_Y_SIZE; i++)
    {
        #if DEBUG_FLAG
        printf("looping, i=%d\n", i);
        #endif
        for(int k = 0; k < MAP_X_SIZE; k++)
        {
            #if DEBUG_FLAG
            printf("looping, k=%d\n", k);
            #endif
            cells[i][k] = (cell)1;
        }
    }
    return (map)cells;
}

int gen_terrain(map gameMap)
{
    printf("you've invoked generate_map\n");
    return 0;
}
