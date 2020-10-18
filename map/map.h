#include <stdint.h>
#include <stdbool.h>
#ifndef MAP_DEFS
#define MAP_DEFS
#define MAP_X_SIZE 100
#define MAP_Y_SIZE 40
#define WALL 1 /*used for non-walkable cells*/
#define FLOOR 0
#endif

typedef uint8_t cell;
typedef cell map[MAP_Y_SIZE][MAP_X_SIZE];
void init_map(cell[MAP_Y_SIZE][MAP_X_SIZE]);
int gen_terrain(map, int, int);

//save functions will go in ../io
