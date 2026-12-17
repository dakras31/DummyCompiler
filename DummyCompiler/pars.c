#include <stdio.h>
#include <string.h>
#include "pars.h"
#include "scan.h"
#include "table.h"
#include "gen.h"
#include "error.h"

static int local_offset = 0;

static void ExpectLex(tLex expected, const char* msg) {
    if (Lex == expected)
        NextLex();
    else
        Expected(msg);
}

static void ParseExpression(void);

// Разбор первичного выражения: число, переменная или вызов функции f(a, b)
static void ParsePrimary(void) {
    if (Lex == lexNum) {
        GenLoadNum(Num);
        NextLex();
    }
    else if (Lex == lexName) {
        tName ident;
        strcpy(ident, Name);
        NextLex();

        if (Lex == lexLPar) {
            // Вызов функции: ident(arg1, arg2, ...)
            NextLex();
            int arg_count = 0;
            if (Lex != lexRPar) {
                while (1) {
                    ParseExpression();
                    GenPush();
                    arg_count++;
                    if (Lex == lexComma)
                        NextLex();
                    else
                        break;
                }
            }
            ExpectLex(lexRPar, "')'");
            GenCallFunc(ident, arg_count);
        }
        else {
            // Чтение переменной из таблицы символов
            tObj* obj = Find(ident);
            GenLoadVar(obj->Val);
        }
    }
    else if (Lex == lexLPar) {
        NextLex();
        ParseExpression();
        ExpectLex(lexRPar, "')'");
    }
    else {
        Error("Ожидается операнд выражения");
    }
}

// Разбор арифметического выражения (+, -)
static void ParseExpression(void) {
    ParsePrimary();
    while (Lex == lexPlus || Lex == lexMinus) {
        tLex op = Lex;
        NextLex();
        GenPush();
        ParsePrimary();
        if (op == lexPlus)
            GenAdd();
        else
            GenSub();
    }
}

// Разбор одного оператора внутри тела функции
static void ParseStatement(void) {
    if (Lex == lexINT) {
        // Объявление локальной переменной: int a = 1;
        NextLex();
        if (Lex != lexName) Expected("имя переменной");

        local_offset += 4;
        tObj* var_obj = NewName(Name, catVar);
        var_obj->Typ = typInt;
        var_obj->Val = local_offset;
        NextLex();

        if (Lex == lexAss) {
            NextLex();
            ParseExpression();
            GenStoreVar(var_obj->Val);
        }
        ExpectLex(lexSemi, "';'");
    }
    else if (Lex == lexRETURN) {
        // Возврат значения: return a + b;
        NextLex();
        if (Lex != lexSemi) {
            ParseExpression();
        }
        ExpectLex(lexSemi, "';'");
        GenReturnExpr();
    }
    else if (Lex == lexName) {
        if (strcmp(Name, "printf") == 0) {
            // Специальная обработка printf("...", arg1, arg2, ...)
            NextLex();
            ExpectLex(lexLPar, "'('");
            if (Lex != lexStr) Expected("строка формата в printf");

            int str_id = GenStringLiteral(StrVal);
            NextLex();

            int arg_count = 0;
            while (Lex == lexComma) {
                NextLex();
                ParseExpression();
                GenPush();
                arg_count++;
            }
            ExpectLex(lexRPar, "')'");
            ExpectLex(lexSemi, "';'");
            GenCallPrintf(str_id, arg_count);
        }
        else {
            // Обычный вызов функции (например, getchar();) или присваивание
            tName ident;
            strcpy(ident, Name);
            NextLex();

            if (Lex == lexLPar) {
                NextLex();
                int arg_count = 0;
                if (Lex != lexRPar) {
                    while (1) {
                        ParseExpression();
                        GenPush();
                        arg_count++;
                        if (Lex == lexComma) NextLex();
                        else break;
                    }
                }
                ExpectLex(lexRPar, "')'");
                ExpectLex(lexSemi, "';'");
                GenCallFunc(ident, arg_count);
            }
            else if (Lex == lexAss) {
                tObj* obj = Find(ident);
                NextLex();
                ParseExpression();
                GenStoreVar(obj->Val);
                ExpectLex(lexSemi, "';'");
            }
            else {
                Error("Неизвестная конструкция с идентификатором");
            }
        }
    }
    else {
        Error("Неожиданный оператор в теле функции");
    }
}

// Разбор определения функции: int summ(int a, int b) { ... } или void main() { ... }
static void ParseFunction(void) {
    tType ret_type = typNone;
    if (Lex == lexINT) {
        ret_type = typInt;
        NextLex();
    }
    else if (Lex == lexVOID) {
        ret_type = typNone;
        NextLex();
    }
    else {
        Expected("тип возвращаемого значения ('int' или 'void')");
    }

    if (Lex != lexName) Expected("имя функции");
    tName func_name;
    strcpy(func_name, Name);

    tObj* func_obj = NewName(func_name, catStProc);
    func_obj->Typ = ret_type;
    NextLex();

    ExpectLex(lexLPar, "'('");
    OpenScope();
    local_offset = 0;

    // Разбор списка параметров функции
    tName param_names[8] = { 0 };
    int param_count = 0;
    if (Lex != lexRPar) {
        while (1) {
            ExpectLex(lexINT, "'int'");
            if (Lex != lexName) Expected("имя параметра");
            strcpy(param_names[param_count++], Name);
            NextLex();

            if (Lex == lexComma)
                NextLex();
            else
                break;
        }
    }
    ExpectLex(lexRPar, "')'");

    // Резервируем место в стеке (с запасом под локальные переменные) и генерируем пролог
    GenFunctionHeader(func_name, 64);

    for (int i = 0; i < param_count; i++) {
        local_offset += 4;
        tObj* p_obj = NewName(param_names[i], catVar);
        p_obj->Typ = typInt;
        p_obj->Val = local_offset;
        GenParamToStack(i, local_offset);
    }

    ExpectLex(lexLBrace, "'{'");
    while (Lex != lexRBrace && Lex != lexEOT) {
        ParseStatement();
    }
    ExpectLex(lexRBrace, "'}'");

    GenFunctionEnd();
    CloseScope();
}

void Compile(void) {
    printf("[Pars] Начало синтаксического анализа C-файла...\n");
    OpenScope(); // Глобальная область видимости (функции)

    while (Lex != lexEOT) {
        ParseFunction();
    }

    CloseScope();
    printf("[Pars] Синтаксический анализ успешно завершён.\n");
}
