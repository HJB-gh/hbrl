#include <stdint.h>
#ifndef MAP_DEFS
#define MAP_DEFS
#define MAP_X_SIZE 256
#define MAP_Y_SIZE 256
#endif

typedef uint8_t cell;
typedef cell** map;
map init_map(cell[][MAP_Y_SIZE]);
int gen_terrain(map);

//save functions will go in ../io
