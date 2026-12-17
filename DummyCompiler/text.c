/* Драйвер исходного текста (text.c) */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "text.h"
#include "location.h" 

#define TABSIZE 3
#define TRUE 1
#define FALSE 0

// Физическое выделение памяти для переменных управления текстом
int ResetError = TRUE;
const char* Message = "Файл не открыт";
int Ch = chEOT;

int Line = 1;

static FILE* f = NULL;

// !!! ВАЖНО: Опережающее объявление для предотвращения ошибок рекурсии в MSVC !!!
void NextCh(void);

void NextCh(void) {
    if ((Ch = fgetc(f)) == EOF) {
        Ch = chEOT;
    }
    else if (Ch == '\n') {
        puts("");
        Line++;
        Pos = 0;
        Ch = chEOL;
    }
    else if (Ch == '\r') {
        NextCh(); // Теперь рекурсивный вызов абсолютно безопасен
    }
    else if (Ch != '\t') {
        putchar(Ch);
        Pos++;
    }
    else {
        do {
            putchar(' ');
        } while (++Pos % TABSIZE);
    }
}

void ResetText(void) {
    if (Path == NULL) {
        puts("Формат вызова:\n O <входной файл>");
        exit(1);
    }
    else if ((f = fopen(Path, "r")) == NULL) {
        ResetError = TRUE;
        Message = "Входной файл не найден";
    }
    else {
        ResetError = FALSE;
        Message = "Ok";
        Pos = 0;
        Line = 1;
        NextCh(); // Первый запуск чтения
    }
}

void CloseText(void) {
    if (f != NULL) {
        fclose(f);
        f = NULL;
    }
}
