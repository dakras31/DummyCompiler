/* Текущая позиция в исходном тексте (location.c) */
#include <stdlib.h>
#include "location.h"

// ЕДИНСТВЕННОЕ место определения этих переменных в проекте!
//int Line = 1;
int Pos = 0;
int LexPos = 0;
char* Path = NULL;

void InitLocation(void) {
    //Line = 1; //Check text.c/.h
    Pos = 0;
    LexPos = 0;
}
