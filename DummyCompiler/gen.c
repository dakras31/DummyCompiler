#include <stdio.h>
#include <stdlib.h>
#include "gen.h"

static FILE* asm_file = NULL;

void InitGen(void) {
    printf("[Gen] Создание промежуточного файла ассемблера: output.s\n");
    asm_file = fopen("output.s", "w");
    if (!asm_file) {
        fprintf(stderr, "Ошибка: не удалось создать output.s\n");
        exit(1);
    }

    // Переключаем синтаксис на Intel (привычный mov dst, src)
    fprintf(asm_file, ".intel_syntax noprefix\n");
}

void GenFunctionHeader(const char* name) {
    // В macOS (условие __APPLE__) символы функций требуют подчеркивания _main
#if defined(__APPLE__)
    fprintf(asm_file, ".global _%s\n", name);
    fprintf(asm_file, "_%s:\n", name);
#else
    fprintf(asm_file, ".global %s\n", name);
    fprintf(asm_file, "%s:\n", name);
#endif

    // Стандартный пролог функции x86_64
    fprintf(asm_file, "    push rbp\n");
    fprintf(asm_file, "    mov rbp, rsp\n");
}

void GenReturn(int value) {
    // По соглашению вызовов x86_64 результат возвращается через регистр EAX/RAX
    fprintf(asm_file, "    mov eax, %d\n", value);

    // Эпилог функции и возврат управления
    fprintf(asm_file, "    pop rbp\n");
    fprintf(asm_file, "    ret\n");
}

void LinkOutput(void) {
    if (asm_file) {
        fclose(asm_file);
        asm_file = NULL; // Защита от повторного закрытия
    }

    printf("[Gen] Вызов системного компилятора/линкера для ассемблирования...\n");

    // Корректируем имя выходного файла в зависимости от ОС
#if defined(_WIN32) || defined(_WIN64)
    const char* cmd = "gcc output.s -o result.exe";
    const char* exec_name = "result.exe";
#else
    const char* cmd = "gcc output.s -o result";
    const char* exec_name = "result";
#endif

    // Запуск системного GCC
    int ret = system(cmd);

    if (ret == 0) {
        printf("[Gen] Успех! Нативный исполняемый файл '%s' готов к запуску.\n", exec_name);
        remove("output.s"); // Очищаем временный ассемблерный файл
    }
    else {
        fprintf(stderr, "[Gen] Ошибка линковки системным компилятором. Код возврата: %d\n", ret);
    }
}
