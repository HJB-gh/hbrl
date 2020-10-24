/*typedef structs, declare constants and function signatures for writing the 
gamestate to stdout in an organised fashion. Basically simplified homebrew curses*/

/*the basic idea is to use panels arranged by z levels to populate an output
buffer with the characters necessary to display a pseudo-gui with
notifications, gamestate, menus, etc*/

#define WINDOW_WIDTH 80 //Can I get the current terminal's dimensions dynamically?
#define WINDOW_HEIGHT 80
#define DEFAULT_BORDER_CHAR '#'

typedef struct display_profile {
    char x_border_char;
    char y_border_char;
    char tl_corner_char;
    char tr_corner_char;
    char br_corner_char;
    char bl_corner_char;
}

typedef struct panel {
    bool used = false; //panels should be re-used. avoid memleaks.
    bool occluded = false; //is this panel going to be printed?
    uint_8 width = 0;
    uint_8 height = 0;
    uint_8 x = 0; //top left corner position within window (column)
    uint_8 y = 0; //top left corner position within window (row)
    uint_8 z = 0; //top left corner position within window (depth)
}
    
