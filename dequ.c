#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "dequ.h"
#define MAXLENINT 12;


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
    int zn;
    if (isEmpty(d)){
        return 0;
    }
    int val = 0;

    for (int i=0; i<=k; i++){
        val = popFront(d);
        pushBack(d, val);
    }

    for (int i=0; i<=k; i++){
        popBack(d);
        pushFront(d, zn);
    }
}

void toFile(Deq *d, char *myfile, char *Mode){
    int x;
    FILE *fp= fopen(myfile, Mode);
    Deq dvr;
    makeDeq(&dvr);
    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }
    while (!isEmpty(d)){
        x=popFront(d);
        fprintf(fp, "%d ", x);
        pushBack(&dvr, x);
    }
    while (!isEmpty(&dvr)){
        x=popFront(&dvr);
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

void toStr(Deq *d, char *ss){
    int x;
    int x1;
    Deq dd;
    char s1[12];
    char simb;
    int len=0;
    int otr=0;
    ss="\n";
    makeDeq(&dd);
    while (!isEmpty(d)){
        x=popFront(d);
        x1=x;
        if (x1<0){
            otr=1;
            x1*=(-1);
        }
        while (x1>0){
            
        }
        
        

        pushBack(&dd, x);
    }

    while (!isEmpty(&dd)){
        x=popBack(&dd);
        pushFront(d, x);
    }
    
    
}

