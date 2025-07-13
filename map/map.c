#include "map.h"
#include "../debug.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WALL 1
//these are used in the BSP gen thing
#define MIN_ROOM_W 2
#define MIN_ROOM_H 2
int drunkwalk_mapgen(map *);
int bsp_mapgen(map *);
int bsp(map *, int, int, bool);
//state setup funcs
map* allocmap(uint8_t w, uint8_t h)
{   
  #ifdef DEBUG_FLAG
  printf("allocmap invoked\n"); 
  #endif
  map* newmap = (map*)malloc(sizeof(map));
  cell* cells = (cell*)malloc(sizeof(cell) * w * h);
  //initialize all cells to 1.
  //need to malloc in here
  for(int i = 0; i < w*h; i++)//i don't like this v much - better to use memcpy?
  {
    cells[i] = (cell)WALL; /*set cell to "wall"*/
  }
  newmap->cells = cells;
  newmap->h = h;
  newmap->w = w;
  return newmap;
}

void freemap(map* gameMap)
{
  #ifdef DEBUG_FLAG
  printf("freemap started\n"); 
  #endif
  free(gameMap->cells);
  free(gameMap);
}
/*needs to have a generation algorithm argument - maybe*/
int genterrain(map* gameMap)//y and x will replace X,Y SIZE defs
{
  #ifdef DEBUG_FLAG
  printf("you've invoked generate_map\n");
  #endif
  //replace with randomly selected function ptrs
  return bsp_mapgen(gameMap);
  #ifdef DEBUG_FLAG
  printf("generate map finished\n"); 
  #endif
}

//always returns 0
int drunkwalk_mapgen(map* mapptr)
{
  /*use this to ensure that we visit some portion of the map at least once*/
  map m = *mapptr;
  cell* cells = m.cells;
  int limit = m.h * m.w / 2;
  int c = 0;
  int xi, yi;
  srand(time(NULL)); //I will eventually need a better solution for rng
  int i = 0;
  int d = 0; //d for delta, used for changing positions
  //find starting position
  xi = rand() % m.w ;
  yi = rand() % m.h ; //this might segfault
  //assumes cells are initially set to WALL 
  #ifdef DEBUG_FLAG
  //printf("prepare to walk!\n");
  #endif
  while (c < limit)
  {
    if(cells[(yi*m.w)+xi] == WALL)
    {
        #ifdef DEBUG_FLAG
        //printf("setting xi: %d, yi: %d\n", xi, yi);
        #endif
        c++;
        cells[(yi*m.w)+xi] = FLOOR;
    }
    i = (rand() % 4) - 1;
    (i == 2) ? d=d : (d=i);
    if (yi + d < m.h && yi + d > 0) yi+=d;
    i = (rand() % 4) - 1;
    (i == 2) ? d=d : (d=i);
    if (xi + d < m.w-1 && xi + d > 0) xi+=d; 

    #ifdef DEBUG_FLAG
    for(int i = 0; i < m.h; i++)
    {
      for(int k = 0; k < m.w; k++)
      {
        if(cells[(i*m.w)+k] == WALL)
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
    printf("xi: %d, yi: %d, c:%d\n", xi, yi, c);
    if(c < limit)
    {
      //luv me control chars
      printf("\x1b[%dA", m.h+1);
      printf("\x1b[%dD", m.w);
    }
    #endif
  }
  return 0; 
}

//gonna do something neat with this.
int bsp_mapgen(map * gameMap)
{
  //Iterative BSP?
  //I think I need a linked list?
  //Assume cells are set to 'WALL'
  //Thinking about how to do this properly is fun.

  srand(time(NULL)); //I will eventually need a better solution for rng
  map m = *gameMap;
  cell* cells = m.cells;
  uint8_t split_w = gameMap->w;
  uint8_t split_h = gameMap->h;
  //First - decide to split horizontally or vertically first (random).
  //Integer div always rounds towards zero.
  if (rand() % 2 == 0){
    //kick off recursion
    split_w = split_w / 2;
    bsp(gameMap, split_w, split_h, false);
  } else {
    split_h = split_h / 2;
    bsp(gameMap, split_w, split_h, true);
  }

  #ifdef DEBUG_FLAG
  for(int i = 0; i < m.h; i++)
  {
    for(int k = 0; k < m.w; k++)
    {
      if(cells[(i*m.w)+k] == WALL)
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
  #endif
  return 0;
}

//vsplit bool -> vertical split
//x, y -> horizontal and vertical offsets of the room, respectively.
//you can put the x,y offset into the gameMap pointer.
int bsp(map * gameMap, int split_w, int split_h, bool vsplit){
  //check for terminal case?
  if(split_w > MIN_ROOM_W || split_h > MIN_ROOM_H){
    //non-terminal case! recurse! 
    //vertical split - i.e. y axis(height) is split
    vsplit ? split_w=split_w/2 : split_h=split_h/2;
    bsp(gameMap, w, h, !vsplit)
  }
  //recursion done, FLOOR time.
  //nested loops, FUN! - learn memcpy
  for(int i = 0; i<h; i++){
    for(int k = 0; i<w; i++){
      cells[(h*i)+k]=FLOOR;//this function is retarded, what were you thinking?
    }
  }
  return 0;
}
   

