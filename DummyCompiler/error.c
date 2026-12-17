/* Обработка ошибок (error.c) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "location.h"
#include "text.h"
#include "error.h" // Подключаем собственный интерфейс ошибок, если он есть

// Ошибка C-типов решена: меняем char* на const char*, 
// чтобы функция могла принимать и обычные строки, и константный Message ("Файл не открыт")
void Error(const char* Msg) {
    int i;
    int ELine = Line; // Переменная Line успешно подтягивается из location.h

    // Выматываем строку до конца, используя Ch и NextCh() из text.h
    while (Ch != chEOL && Ch != chEOT) {
        NextCh();
    }

    if (Ch == chEOT) {
        puts("");
    }

    // Печатаем стрелочку ^ строго под ошибочной лексемой
    for (i = 1; i < LexPos; i++) {
        putchar(' ');
    }

    printf("^\n(Строка %i) Ошибка: %s\n\nНажмите ВВОД ", ELine, Msg);

    // Ожидание нажатия Enter пользователя перед выходом
    while (getchar() != '\n');

    // Выход из компилятора (можно заменить на EXIT_FAILURE, если сборка упала)
    exit(EXIT_SUCCESS);
}

void Expected(const char* Msg) {
    char message[80];
    strcpy(message, "Ожидается ");
    // strcat безопасен, так как размер буфера 80 символов
    strcat(message, Msg);
    Error(message);
}

void Warning(const char* Msg) {
    printf("\nПредупреждение: %s\n", Msg);
}
