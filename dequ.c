#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "dequ.h"


int isEmpty(Deq *d){
    return d->BegL == NULL;
}

void makeDeq(Deq *d){
    d->BegL = NULL;
    d->EndL = NULL;
}

void pushFront(Deq *d, int value){
    Elem *p = (Elem *)malloc(sizeof(Elem));
    p->inf = value;
    p->prev = NULL;
    p->next = d->BegL;

    if (isEmpty(d)){
        d->EndL=p;
    }
    else{
        d->BegL->prev = p;
    }
    d->BegL= p;
}

void pushBack(Deq *d, int value){
    Elem *p = (Elem *)malloc(sizeof(Elem));
    p->inf = value;
    p-> next = NULL;
    p-> prev = d->EndL;

    if (isEmpty(d)){
        d->BegL = p;
    }
    else{
        d->EndL->next = p;
    }
    d->EndL = p;
}

int popFront(Deq *d){
    if (isEmpty(d)){
        return INT_MIN;
    }
    Elem *p = d->BegL;
    int value = p->inf;
    d->BegL = p->next;
    if (d->BegL !=NULL){
        d->BegL->prev= NULL;
    }
    else{
        d->EndL = NULL;
    }
    free(p);
    return value;
}

int popBack(Deq *d){
    if (isEmpty(d)){
        return INT_MIN;
    }
    Elem *p = d->EndL;
    int value = p->inf;
    d->EndL= p->prev;
    if (d->EndL!=NULL){
        d->EndL->next = NULL;
    } else{
        d->BegL = NULL;
    }
    free(p);
    return value;
}

int getEl(Deq *d, int k){
    if (isEmpty(d)){
        return 0;
    }
    int val = 0;

    for (int i=0; i<=k; i++){
        val = popFront(d);
        pushBack(d, val);
    }

    for (int i=0; i<=k; i++){
        int zn=popBack(d);
        pushFront(d, zn);
    }
}

void toFile(Deq *d, char *myfile, char *what_to_do){
    FILE *fp= fopen(myfile, what_to_do);
    Deq dvr;
    makeDeq(&dvr);
    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }
    while (!isEmpty(d)){
        int x=popFront(d);
        fprintf(fp, "%d ", x);
        pushBack(&dvr, x);
    }
    while (!isEmpty(&dvr)){
        int x=popFront(&dvr);
        pushBack(d, x);
    }
    fprintf(fp, "\n");
    
    if (ferror(fp)){
        printf("Была ошибка\n");
    }

    if (fclose(fp)!=0){
        printf("Ошибка!\n");
    }
}
