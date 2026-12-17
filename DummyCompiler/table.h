#ifndef TABLE_H
#define TABLE_H

#include "location.h"

/* Категории имён */
typedef enum {
    catConst, catVar, catType,
    catStProc, catModule, catGuard
} tCat;

/* Типы */
typedef enum {
    typNone, typInt, typBool
} tType;

typedef struct tObjDesc {
    tName Name;            /* Единый тип имени (32 байта) */
    tCat Cat;              /* Категория имени */
    tType Typ;             /* Тип */
    int Val;               /* Значение */
    struct tObjDesc* Prev; /* Указатель на пред. имя */
} tObj;

void InitNameTable(void);
void Enter(char* N, tCat C, tType T, int V);
tObj* NewName(char* Name, tCat Cat);
tObj* Find(char* Name);
void OpenScope(void);
void CloseScope(void);
tObj* FirstVar(void);
tObj* NextVar(void);

#endif /* TABLE_H */
