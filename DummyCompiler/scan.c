#include <string.h>
#include <ctype.h>
#include <limits.h>
#include "scan.h"
#include "text.h"
#include "location.h"
#include "error.h"

#define KWNUM 3

tLex Lex;
tName Name;
char StrVal[STRLEN];
int Num;

typedef char tKeyWord[10];

static int nkw = 0;
static struct {
    tKeyWord Word;
    tLex Lex;
} KWTable[KWNUM];

static void EnterKW(const char* NameKW, tLex LexVal) {
    if (nkw < KWNUM) {
        strcpy(KWTable[nkw].Word, NameKW);
        KWTable[nkw++].Lex = LexVal;
    }
}

static tLex TestKW(void) {
    for (int i = nkw - 1; i >= 0; i--) {
        if (strcmp(Name, KWTable[i].Word) == 0)
            return KWTable[i].Lex;
    }
    return lexName;
}

static void Ident(void) {
    int i = 0;
    do {
        if (i < NAMELEN - 1)
            Name[i++] = (char)Ch;
        else
            Error("Слишком длинное имя");
        NextCh();
    } while (isalnum(Ch) || Ch == '_');
    Name[i] = '\0';
    Lex = TestKW();
}

static void Number(void) {
    Lex = lexNum;
    Num = 0;
    do {
        int d = Ch - '0';
        if ((INT_MAX - d) / 10 >= Num)
            Num = 10 * Num + d;
        else
            Error("Слишком большое число");
        NextCh();
    } while (isdigit(Ch));
}

static void StringLit(void) {
    int i = 0;
    NextCh(); // пропускаем открывающую кавычку "
    while (Ch != '"' && Ch != chEOL && Ch != chEOT) {
        if (i < STRLEN - 1)
            StrVal[i++] = (char)Ch;
        else
            Error("Слишком длинная строка");
        NextCh();
    }
    if (Ch != '"')
        Error("Незакрытая строковая константа");
    StrVal[i] = '\0';
    NextCh(); // пропускаем закрывающую кавычку "
    Lex = lexStr;
}

void NextLex(void) {
    while (Ch == chSpace || Ch == chTab || Ch == chEOL || Ch == '\r')
        NextCh();

    // Пропуск препроцессора (#include <stdio.h>) и однострочных комментариев //
    if (Ch == '#') {
        while (Ch != chEOL && Ch != chEOT)
            NextCh();
        NextLex();
        return;
    }

    LexPos = Pos;
    if (isalpha(Ch) || Ch == '_')
        Ident();
    else if (isdigit(Ch))
        Number();
    else if (Ch == '"')
        StringLit();
    else {
        switch (Ch) {
        case ';': NextCh(); Lex = lexSemi; break;
        case ':': NextCh(); Lex = lexColon; break;
        case '.': NextCh(); Lex = lexDot; break;
        case ',': NextCh(); Lex = lexComma; break;
        case '{': NextCh(); Lex = lexLBrace; break;
        case '}': NextCh(); Lex = lexRBrace; break;
        case '(': NextCh(); Lex = lexLPar; break;
        case ')': NextCh(); Lex = lexRPar; break;
        case '+': NextCh(); Lex = lexPlus; break;
        case '-': NextCh(); Lex = lexMinus; break;
        case '*': NextCh(); Lex = lexMult; break;
        case '/':
            NextCh();
            if (Ch == '/') {
                while (Ch != chEOL && Ch != chEOT) NextCh();
                NextLex();
            }
            else {
                Lex = lexDIV;
            }
            break;
        case '=':
            NextCh();
            if (Ch == '=') { NextCh(); Lex = lexEQ; }
            else Lex = lexAss;
            break;
        case '!':
            NextCh();
            if (Ch == '=') { NextCh(); Lex = lexNE; }
            else Error("Недопустимый символ '!'");
            break;
        case '<':
            NextCh();
            if (Ch == '=') { NextCh(); Lex = lexLE; }
            else Lex = lexLT;
            break;
        case '>':
            NextCh();
            if (Ch == '=') { NextCh(); Lex = lexGE; }
            else Lex = lexGT;
            break;
        case chEOT: Lex = lexEOT; break;
        default: Error("Недопустимый символ");
        }
    }
}

void InitScan(void) {
    nkw = 0;
    EnterKW("int", lexINT);
    EnterKW("void", lexVOID);
    EnterKW("return", lexRETURN);
    NextLex();
}
