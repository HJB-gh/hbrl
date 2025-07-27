#include "map.h"
#include "../debug.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>//why is this here?
#include <string.h>
#include <unistd.h>
#define WALL 1
//these are used in the BSP gen thing
#define MIN_ROOM_W 3//includes walls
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
  memset(cells, WALL, m.w * m.h);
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
      printf("\x1b[%dF", m.h+1);
    }
    #endif
  }
  return 0; 
}

//gonna do something neat with this.
int bsp_mapgen(map* gameMap)
{
  srand(time(NULL)); //I will eventually need a better solution for rng
  map m = *gameMap;
  cell* cells = m.cells;
  memset(cells, FLOOR, m.w * m.h);
  //Integer div always rounds towards zero.
  //just split vertically first, KISS
  bsp(gameMap, cells, m.w, m.h, true);

  for(int i = 0; i < gameMap->h; i++)
  {
    for(int k = 0; k < gameMap->w; k++)
    {
      if(gameMap->cells[(i*gameMap->w)+k] == WALL)
      {
        printf("\u2588");
      }
      else if(gameMap->cells[(i*gameMap->w)+k] == DOOR)
      {
        printf("#");
      }
      else 
      {
        printf("-");
      }
    }
    printf("\n");
  }
  return 0;
}

/*vsplit bool -> vertical split?
  room gameMap -> game map.
  w -> pre-split width of room.
  limit -> where the split intersects the normal, the x to the y or the y to the x 
  room -> current division of the space.

  ok - here's how this is going to work.
  alternate between horizontal and vertical splits, see vsplit bool.
  the function checks to see it's possible to go smaller in either dimension.
  If it is, then split either height or width based on the value of vsplit
  This is the part where you need to mess with 'room pointers' i.e. offset 
  pointers into the map
  
  //TODO: 
  //Fill out this comment properly
  //Figure out 'doors' - walkable spaces linking the 'rooms'
*/
int bsp(map* gameMap, cell* room, int w, int limit, bool vsplit){
  //copied from c faqs
  int n = w-MIN_ROOM_W;
  if(n<=MIN_ROOM_W) return 0;
  //double check cfaqs - this looks wrong?
  int split;
  bool kludge = false;//I really don't like doing it like this
  //Don't split on a DOOR cell, there's got to be a neater way to do this
  do {
    split=MIN_ROOM_W + rand() / (RAND_MAX /(n-MIN_ROOM_W+1)+1);
    kludge = false;
    if(vsplit){//I should split this into different functions
      if(*(room+split)==DOOR || *(room+(gameMap->w*limit)+split)==DOOR)
      {
        kludge = true;
        printf("setting kludge\x1b[G");
      }
    } else {
      if(*(room+(gameMap->w*split)+limit)==DOOR || *(room+(gameMap->w*split))==DOOR)
      {
        kludge = true;
        printf("setting kludge\x1b[G");
      }
    }
  } while(kludge);
  //just set some cells to floor
  if(vsplit){
    //need a loop instead of memset - noncontiguous.
    for(int i = 0; i<limit; i++){
      *(room+(gameMap->w*i)+split)=WALL;
    }
    int door_p=1+rand() / (RAND_MAX / (limit-1));//shitty rand-range -- refactor
    *(room+(gameMap->w*door_p)+split)=DOOR;
  } else {
    memset(room+(gameMap->w*split),WALL,limit);
    int door_p=1+rand() / (RAND_MAX / (limit-1));
    *(room+(gameMap->w*split)+door_p)=DOOR;
  } 

  //this is a tremendously stupid way to do this
  //I need to implement a 'renderer'
  #ifdef DEBUG_FLAG
  //work on printing/rendering next
  for(int i = 0; i < gameMap->h; i++)
  {
    for(int k = 0; k < gameMap->w; k++)
    {
      if(gameMap->cells[(i*gameMap->w)+k] == WALL)
      {
        printf("\u2588");
      }
      else if(gameMap->cells[(i*gameMap->w)+k] == DOOR)
      {
        printf("#");
      }
      else 
      {
        printf("-");
      }
    }
    printf("\n");
  }
  sleep(1);
  printf("\x1b[%dF", gameMap->h);
  #endif
  bsp(gameMap, room, limit, split, !vsplit);
  cell* nextroom;
  vsplit ? (nextroom=room+split) : (nextroom=room+(split*gameMap->w));
  bsp(gameMap, nextroom, limit, w-split, !vsplit);

  return 0;
}
   

