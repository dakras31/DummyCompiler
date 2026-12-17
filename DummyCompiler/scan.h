#ifndef SCAN_H
#define SCAN_H

#include "location.h"

typedef enum {
    lexNone, lexName, lexNum,
    lexMODULE, lexIMPORT, lexBEGIN, lexEND,
    lexCONST, lexVAR, lexWHILE, lexDO,
    lexIF, lexTHEN, lexELSIF, lexELSE,
    lexMult, lexDIV, lexMOD, lexPlus, lexMinus,
    lexEQ, lexNE, lexLT, lexLE, lexGT, lexGE,
    lexDot, lexComma, lexColon, lexSemi, lexAss,
    lexLPar, lexRPar,
    lexEOT
} tLex;

extern tLex Lex;
extern tName Name;
extern int Num;

void InitScan(void);
void NextLex(void);

#endif /* SCAN_H */
