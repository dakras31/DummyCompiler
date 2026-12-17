#ifndef LOCATION_H
#define LOCATION_H

#define NAMELEN 32
typedef char tName[NAMELEN];

extern int Line;
extern int Pos;
extern int LexPos;
extern char* Path;

void InitLocation(void);

#endif /* LOCATION_H */
