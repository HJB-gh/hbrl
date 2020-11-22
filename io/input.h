/* Custom input handling from a raw mode terminal, at some point this will
need to be aware of the display in order to make radio buttons and scrolling */
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>

#define INPUT_BUF_LEN 80 //arbitrary, I doubt I'll ever need 80 chars of input

//this will probably be sensitive to locale shifts - not my problem though

/*char* getln(); //idk if I'll ever need this, not fleshed out*/
char getch(); //non-blocking
int init_input(); //set up raw mode, save existing settings, flush buffer
