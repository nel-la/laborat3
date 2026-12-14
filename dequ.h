#ifndef DEQU_H
#define DEQU_H
typedef struct elem{
    int inf;
    struct elem *prev;
    struct elem *next;
} Elem;

typedef struct deq{
    Elem *BegL;
    Elem *EndL;
} Deq;

int isEmpty(Deq *d);
void makeDeq(Deq *d);
void pushFront(Deq *d, int value);
void pushBack(Deq *d, int value);
int popFront(Deq *d);
int popBack(Deq *d);
//int knowSize();
int getEl(Deq *d, int k);
// int doNewEl(int k, int val);
void toFile(Deq *d, char *myfile, char *what_to_do);
// Elem* startE();
#endif