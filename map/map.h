#include <stdint.h>
#include <stdbool.h>
#ifndef MAP_DEFS
#define MAP_DEFS
#define MAP_X_SIZE 80 //move this to main, change to 'WIDTH' breaks bsp when messed with
#define MAP_Y_SIZE 40 //move this to main, change to 'HEIGHT'
//go read that sample code?
#define WALL 1 /*used for non-walkable cells*/
#define FLOOR 0
#define DOOR 2 //Temporary, when I implement 'objects' doors will be one of those
#endif

//A map is a 2d array of cells, it should know it's own width and height
//ok, here's how we do this:
//typedef a 'map' struct, main can malloc/free it. Keep init in here

typedef uint8_t cell; //I don't think anything else really needs to know about cell?
//It's weird how you can declare the typedef before the actual struct.
typedef struct map map;//do I even need the typedef?
struct map {
  uint8_t w, h; //why did I do this instead of just using a #DEFINE
  cell* cells ;//careful when you free this. Should have made this an array of ptr ptrs?
};
//typedef cell map[MAP_Y_SIZE][MAP_X_SIZE];
//allocates memory for the cell array, de-garbages the contents as well
map* allocmap(uint8_t, uint8_t);
void freemap(map*);
//why did I write all this alloc stuff? I can just have a regular array that
//I re-use for each level. Unless I want the map to get bigger each level? --
//that's too advanced for now.
int genterrain(map*);//why does this return int?

//save functions will go in ../io
