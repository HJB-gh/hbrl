#include "map.h"
#include "../debug.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>//why is this here?
#include <string.h>
#define WALL 1
//these are used in the BSP gen thing
#define MIN_ROOM_W 2//includes walls
#define MIN_ROOM_H 2
int drunkwalk_mapgen(map*);
int bsp_mapgen(map*);
int bsp(map*, cell*, int, int, bool);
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
  memset(cells, WALL, w * h);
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
        c++;
        cells[(yi*m.w)+xi] = FLOOR;
    }
    //what the fuck was I doing here?
    i = (rand() % 4) - 1;
    (i == 2) ? d=d : (d=i);
    if (yi + d < m.h-1 && yi + d > 0) yi+=d;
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
int bsp_mapgen(map* gameMap)
{
  //Assume cells are set to 'WALL'
  srand(time(NULL)); //I will eventually need a better solution for rng
  map m = *gameMap;
  cell* cells = m.cells;
  //First - decide to split horizontally or vertically first (random).
  //Integer div always rounds towards zero.
  //magic numbers very bad. +1 cells to get to the first cell that needs
  //to be a floor, -2 for w,h to account for walls.
  bool split=(rand()%2==0);
  printf("vsplit inital: %d\n", split);
  bsp(gameMap, cells, gameMap->w, gameMap->h, split);

  #ifdef DEBUG_FLAG
  //work on printing/rendering next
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
        printf("^");
      }
    }
    printf("\n");
  }
  printf("\n\n");
  #endif
  return 0;
}

//vsplit bool -> vertical split
//x, y -> horizontal and vertical offsets of the room, respectively.
//ok - here's how this is going to work.
//alternate between horizontal and vertical splits, see vsplit bool.
/*
  the function checks to see it's possible to go smaller in either dimension.
  If it is, then split either height or width based on the value of vsplit
  This is the part where you need to mess with 'room pointers' i.e. offset 
  pointers into the map

*/
int bsp(map* gameMap, cell* room, int split_w, int split_h, bool vsplit){
  //check for terminal case?
  if(split_w >= MIN_ROOM_W && split_h >= MIN_ROOM_H){
    //non-terminal case! recurse! 
    //vertical split - i.e. y axis(height) is split
    cell* subroom;
    vsplit ? split_w=split_w/2 : (split_h=split_h/2);
    vsplit ? subroom=room+split_w : (subroom=room+((split_h)*gameMap->w));
    bsp(gameMap, subroom, split_w, split_h, !vsplit);
    bsp(gameMap, room, split_w, split_h, !vsplit);
  } else {
    //recursion done, FLOOR time.
    for(int i = 0; i<split_h; i++){
      memset(room+1, FLOOR, split_w);
      //slowly iterate "down" the room 
      room+=gameMap->w;
    }
  }
  return 0;
}
   

