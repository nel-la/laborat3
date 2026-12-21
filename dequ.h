#ifndef DEQU_H
#define DEQU_H
typedef struct elem{
    int inf;
    struct elem *prev;
    struct elem *next;
} TElem;

typedef struct deq{
    TElem *BegL;
    TElem *EndL;
} TDeq;


int isEmpty(TDeq *pd);
void makeDeq(TDeq *pd);
void clearDeq(TDeq *pd);
void pushFront(TDeq *pd, int nvalue);
void pushBack(TDeq *pd, int nvalue);
int popFront(TDeq *pd);
int popBack(TDeq *pd);
int setEl(TDeq *pd, int ind, int newVal);
void toFile(TDeq *pd, char *szmyfile, char *Mode);
char* toStr(TDeq *pd);
#endif