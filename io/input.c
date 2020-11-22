#include "input.h"

struct termios bup; //used to hold onto original terminal settings

void resetTerm()
{ 
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &bup);
} 

int init_input()
{    
    tcgetattr(STDIN_FILENO, &bup); //backup default settings
    atexit(resetTerm);//super useful stdlib function - remember it

    /*this is how you disable character echoing*/
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag &= ~(ECHO | ICANON);//semi raw, there's more settings to change
    //need to make it non-blocking
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    //TODO: error handling - need to check errno, etc.
    /*
    char c;
    printf("program running\n");
    while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q')
    {
         printf("key pressed\n");
    }
    printf("program ending\n");
    //tcsetattr(STDIN_FILENO, TCSAFLUSH, &bup);*/
    return 0;
}

//untested, I'm not sure how "return '\0';" is going to behave
char getch(){
    char c;
    //check error handling
    if(read(STDIN_FILENO, &c, 1) == 1) {return c;}
    return '\0';
}
