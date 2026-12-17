#include <string.h>
#include <stdio.h>
#include "text.h"
#include "scan.h"
#include "gen.h"
#include "location.h"
#include "table.h"
#include "pars.h"

// ЗДЕСЬ БОЛЬШЕ НЕТ СТРОК Path, Message, LexPos, Ch, ResetError!
// Все они теперь безопасно импортируются через заголовочные файлы.

static void Init(void) {
    ResetText();
    if (ResetError) {
        // Приведение типов const char* к char* для вашей функции Error
        Error((char*)Message);
    }
    InitScan();
    InitLocation();
    InitNameTable();
    InitGen();
}

static void Done(void) {
    CloseText();
    LinkOutput();
}

int main(int argc, char* argv[]) {
    puts("\nНативный компилятор языка C");
    if (argc <= 1)
        Path = NULL;
    else
        Path = argv[1]; // Фиксируем взятие строки пути из аргументов

    Init();
    Compile();
    Done();
    return 0;
}
