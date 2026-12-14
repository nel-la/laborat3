#include <stdio.h>
#include <stdlib.h>
#include "dequ.h"

// Elem *BegL= NULL;
// Elem *EndL = NULL;
//Elem *p;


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
        return -1; // поменять на мин отриц число, потому что ошибка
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
        return -1; // same as выше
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

// int getSize(){
// int knowSize(){ // no
//     int n = 0;
//     Elem *p= BegL;
//     while (p!=NULL){
//         n++;
//         p=p->next;
//     }
//     return n;
// }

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

// int doNewEl(int k, int val){
//     int n= knowSize();
//     for (int i=0; i<n; i++){
//         int p = popFront();
//         if (i==k){
//             pushBack(val);
//         }
//         else{
//             pushBack(p);
//         }
//         //pushBack(popFront());
//     }
// }


void toFile(Deq *d, char *myfile, char *what_to_do){
    FILE *fp= fopen(myfile, what_to_do);

    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }

    Elem *p=d->BegL;
    while (p!= NULL){
        fprintf(fp, "%d ", p->inf);
        p = p->next;
    }
    
    fprintf(fp, "\n");
    
    if (ferror(fp)){
        printf("Была ошибка\n");
    }

    if (fclose(fp)!=0){
        printf("Ошибка!\n");
    }
    //else{
    //    printf("Всё записалось в файл\n");
    //}
}

// Elem* startE(){
//     return d->BegL;
// }