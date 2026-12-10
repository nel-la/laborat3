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

int knowSize(){
    int n = 0;
    Elem *p= BegL;
    while (p!=NULL){
        n++;
        p=p->next;
    }
    return n;
}

int getEl(int k){
    int n=knowSize();
    for (int i=0; i<k; i++){
        pushBack(popFront());
    }
    int val=popFront();
    pushFront(val);

    for (int i=0; i<n-1-k; i++){
        pushBack(popFront());
    }
    return val;
}

int doNewEl(int k, int val){
    int n= knowSize();
    for (int i=0; i<k; i++){
        pushBack(popFront());
    }
    popFront()
    pushFront(val);
    for (int i=0; i<n-1-k; i++){
        pushBack(popFront());
    }
}


void toFile(char *myfile, char *what_to_do){
    FILE *fp= fopen(myfile, what_to_do);

    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }

    Elem *p=BegL;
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

Elem* startE(){
    return BegL;
}