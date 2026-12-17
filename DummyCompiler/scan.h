#ifndef SCAN_H
#define SCAN_H

#include "location.h"

#define STRLEN 256

typedef enum {
    lexNone, lexName, lexNum, lexStr,
    lexINT, lexVOID, lexRETURN,
    lexPlus, lexMinus, lexMult, lexDIV, lexMOD,
    lexEQ, lexNE, lexLT, lexLE, lexGT, lexGE,
    lexAss, lexDot, lexComma, lexColon, lexSemi,
    lexLPar, lexRPar, lexLBrace, lexRBrace,
    lexEOT
} tLex;

extern tLex Lex;
extern tName Name;
extern char StrVal[STRLEN];
extern int Num;

void InitScan(void);
void NextLex(void);

#endif /* SCAN_H */
