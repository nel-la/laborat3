#ifndef DEQU_H
#define DEQU_H
typedef struct elem{
    int inf;
    struct elem *prev;
    struct elem *next;
} Elem;
int isEmpty();
void pushFront(int value);
void pushBack( int value);
int popFront();
int popBack();
int knowSize();
int getEl(int k);
int doNewEl(int k, int val);
void toFile(char *myfile, char *what_to_do);
Elem* startE();
#endif