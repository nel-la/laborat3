#include <stdio.h>
#include <stdlib.h>
#include "dequ.h"

Elem *BegL= NULL;
Elem *EndL = NULL;
//Elem *p;

int isEmpty(){
    return BegL == NULL;
}

void pushFront(int value){
    Elem *p = (Elem *)malloc(sizeof(Elem));
    p->inf = value;
    p->prev = NULL;
    p->next = BegL;

    if (isEmpty()){
        EndL=p;
    }
    else{
        BegL->prev = p;
    }
    BegL= p;
}

void pushBack( int value){
    Elem *p = (Elem *)malloc(sizeof(Elem));
    p->inf = value;
    p-> next = NULL;
    p-> prev = EndL;

    if (isEmpty()){
        BegL = p;
    }
    else{
        EndL->next = p;
    }
    EndL = p;
}

int popFront(){
    if (isEmpty()){
        return -1; // поменять на мин отриц число, потому что ошибка
    }
    Elem *p = BegL;
    int value = p->inf;
    BegL = p->next;
    if (BegL !=NULL){
        BegL->prev= NULL;
    }
    else{
        EndL = NULL;
    }
    free(p);
    return value;
}

int popBack(){
    if (isEmpty()){
        return -1; // same as выше
    }
    Elem *p = EndL;
    int value = p->inf;
    EndL= p->prev;
    if (EndL!=NULL){
        EndL->next = NULL;
    } else{
        BegL = NULL;
    }
    free(p);
    return value;
}
