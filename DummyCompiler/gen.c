#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gen.h"

static FILE* asm_file = NULL;
static int str_counter = 0;

// Буфер для накопления строковых констант секции .data
static char data_section[8192] = "";

void InitGen(void) {
    printf("[Gen] Создание промежуточного файла ассемблера: output.s\n");
    asm_file = fopen("output.s", "w");
    if (!asm_file) {
        fprintf(stderr, "Ошибка: не удалось создать output.s\n");
        exit(1);
    }
    fprintf(asm_file, ".intel_syntax noprefix\n");
    fprintf(asm_file, ".text\n");
}

void GenFunctionHeader(const char* name, int stack_size) {
    fprintf(asm_file, ".global %s\n", name);
    fprintf(asm_file, "%s:\n", name);
    fprintf(asm_file, "    push rbp\n");
    fprintf(asm_file, "    mov rbp, rsp\n");
    // Выравнивание стека по 16 байт + 32 байта shadow space для Win64 ABI
    int aligned_size = ((stack_size + 32 + 15) / 16) * 16;
    fprintf(asm_file, "    sub rsp, %d\n", aligned_size);
}

void GenParamToStack(int param_index, int stack_offset) {
    const char* regs[] = { "ecx", "edx", "r8d", "r9d" };
    if (param_index < 4) {
        fprintf(asm_file, "    mov DWORD PTR [rbp - %d], %s\n", stack_offset, regs[param_index]);
    }
}

void GenLoadVar(int stack_offset) {
    fprintf(asm_file, "    mov eax, DWORD PTR [rbp - %d]\n", stack_offset);
}

void GenLoadNum(int value) {
    fprintf(asm_file, "    mov eax, %d\n", value);
}

void GenPush(void) {
    fprintf(asm_file, "    push rax\n");
}

void GenAdd(void) {
    fprintf(asm_file, "    pop rcx\n");
    fprintf(asm_file, "    add eax, ecx\n");
}

void GenSub(void) {
    fprintf(asm_file, "    pop rcx\n");
    fprintf(asm_file, "    sub ecx, eax\n");
    fprintf(asm_file, "    mov eax, ecx\n");
}

void GenStoreVar(int stack_offset) {
    fprintf(asm_file, "    mov DWORD PTR [rbp - %d], eax\n", stack_offset);
}

void GenCallFunc(const char* name, int arg_count) {
    // Аргументы сняты со стека в обратном порядке (Win64 ABI: rcx, rdx, r8, r9)
    const char* regs[] = { "ecx", "edx", "r8d", "r9d" };
    for (int i = arg_count - 1; i >= 0; i--) {
        fprintf(asm_file, "    pop rax\n");
        if (i < 4) {
            fprintf(asm_file, "    mov %s, eax\n", regs[i]);
        }
    }
    fprintf(asm_file, "    call %s\n", name);
}

int GenStringLiteral(const char* str) {
    int id = str_counter++;
    char line[512];
    snprintf(line, sizeof(line), ".LC%d:\n    .string \"%s\"\n", id, str);
    strcat(data_section, line);
    return id;
}

void GenCallPrintf(int str_id, int arg_count) {
    // 1-й аргумент printf (форматная строка) -> RCX, остальные -> RDX, R8, R9
    const char* regs[] = { "edx", "r8d", "r9d" };
    for (int i = arg_count - 1; i >= 0; i--) {
        fprintf(asm_file, "    pop rax\n");
        if (i < 3) {
            fprintf(asm_file, "    mov %s, eax\n", regs[i]);
        }
    }
    fprintf(asm_file, "    lea rcx, .LC%d[rip]\n", str_id);
    fprintf(asm_file, "    call printf\n");
}

void GenReturnExpr(void) {
    // Результат уже в EAX
    fprintf(asm_file, "    leave\n");
    fprintf(asm_file, "    ret\n");
}

void GenFunctionEnd(void) {
    fprintf(asm_file, "    mov eax, 0\n");
    fprintf(asm_file, "    leave\n");
    fprintf(asm_file, "    ret\n");
}

void LinkOutput(void) {
    if (asm_file) {
        if (strlen(data_section) > 0) {
            fprintf(asm_file, "\n.data\n%s", data_section);
        }
        fclose(asm_file);
        asm_file = NULL;
    }

    printf("[Gen] Вызов системного компилятора/линкера для ассемблирования...\n");
#if defined(_WIN32) || defined(_WIN64)
    const char* cmd = "gcc output.s -o result.exe";
    const char* exec_name = "result.exe";
#else
    const char* cmd = "gcc output.s -o result";
    const char* exec_name = "result";
#endif

    int ret = system(cmd);
    if (ret == 0) {
        printf("[Gen] Успех! Нативный исполняемый файл '%s' готов к запуску.\n", exec_name);
    }
    else {
        fprintf(stderr, "[Gen] Ошибка линковки. Код возврата: %d\n", ret);
    }
}
