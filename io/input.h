/* Basically just wrapper functions around fgets*/
#include <stdio.h>
#define INPUT_BUF_LEN 80 //arbitrary, I doubt I'll ever need 80 chars of input

//this will probably be sensitive to locale shifts - not my problem though

char* getline();
char getchar();
