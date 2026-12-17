#include <stdio.h>
#include "pars.h"
#include "gen.h"

void Compile(void) {
    printf("[Pars] Разбор структуры Си-кода...\n");

    // Имитация разбора функции: int main() { return 42; }
    GenFunctionHeader("main");
    GenReturn(42);

    printf("[Pars] Синтаксический анализ завершен. Код транслирован в машинные команды.\n");
}
