/*typedef structs, declare constants and function signatures for writing the 
gamestate to stdout in an organised fashion. Basically simplified homebrew curses*/

/*the basic idea is to use panels arranged by z levels to populate an output
buffer with the characters necessary to display a pseudo-gui with
notifications, gamestate, menus, etc*/

/*TODO:
    -dynamic window resizing
    -z conflict resolution for panels
    -superpanel layouts (bootleg css)
    -panel layouts (more bootleg css)
    -intelligent bounds checking: wat do wen panels 2 big 4 display? scroll?
*/
#include <stdlib.h>
#include <unistd.h>
#define WINDOW_WIDTH 100 
#define WINDOW_HEIGHT 80
#define DEFAULT_BORDER_CHAR '#'

/* this will need to be redone
typedef struct {
    char x_border_char;
    char y_border_char;
    char tl_corner_char;
    char tr_corner_char;
    char br_corner_char;
    char bl_corner_char;
} display_profile */
    
//inherits z level from superpanel
typedef struct 
{ 
    uint8_t width;
    uint8_t height;
    uint8_t x; //top left corner position within window (column)
    uint8_t y; //top left corner position within window (row)
} panel;
 
/*use a linked list to create implicit z levels.*/
typedef struct
{
    uint8_t width;
    uint8_t height;
    uint8_t x;
    uint8_t y;
    panel** panels;//list of panels "contained" within this super panel
    void* nxt_sp; //next superpanel "higher" z value implied by lnkd list
    bool visible; //render this?
} superpanel;

/*super structure, eventually will contain more useful info*/
typedef struct
{
    uint8_t width;
    uint8_t height;
    char** rbuf; //"render" buffer for ui.
    bool visible; //Am i even rendering the game? - maybe ^S has been recieved
    superpanel* sp_head; //head of super panel linked list
} display;
 
 
