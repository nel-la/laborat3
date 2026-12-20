#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "dequ.h"
#define MAXLENINT 13
//#define 


int isEmpty(Deq *d){
    return d->BegL == NULL;
}

void makeDeq(Deq *d){
    d->BegL = NULL;
    d->EndL = NULL;
}


void clearDeq(Deq *d){
    while (!isEmpty(d)){
        popFront(d);
    }
    makeDeq(d); 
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

// int getEl(Deq *d, int k){
//     int zn;
//     if (isEmpty(d)){
//         return 0;
//     }
//     int val = 0;

//     for (int i=0; i<=k; i++){
//         val = popFront(d);
//         pushBack(d, val);
//     }

//     for (int i=0; i<=k; i++){
//         popBack(d);
//         pushFront(d, zn);
//     }
// }

int setEl(Deq *d, int ind, int newVal){
    int i=0;
    int tempRemov;
    if (isEmpty(d)){
        return 1; // ош
    }
    while (i<ind && !isEmpty(d)){
        tempRemov=popFront(d);
        pushBack(d, tempRemov);
        i++;
    }
    if (i<ind || isEmpty(d)){
        while ((i>0)){
            tempRemov=popBack(d);
            pushFront(d, tempRemov);
            i--;
        }
        return 1;
    }
    popFront(d);
    pushFront(d, newVal);
    while (i>0){
        tempRemov=popBack(d);
        pushFront(d, tempRemov);
        i--;
    }
    return 0;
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

// void putNumb(int absVal, char *outStr, int *pos){
//     if (absVal >=10){
//         putNumb(absVal/10, outStr, pos);
//     }
//     outStr[(*pos)++]=(char)('0'+ (absVal%10));
// }

char* toStr(Deq *d){
    Deq tempD;
    int val;
    int absVal;
    int isNegative=0;
    int maxLen=16;
    int newMaxLen;
    int lenNow=0;
//
    int tempVal;
    int numLen;
    //char 
    int i;
    char *outStr = (char*)malloc(maxLen);
    char *newStr;
    char numStr[16];
    if (outStr==NULL){
        return NULL;
    }
    outStr[0]='\0';
    makeDeq(&tempD);

    while (!isEmpty(d)){
        val=popFront(d);
        absVal=val;
        isNegative = 0;
        if (absVal<0){
            isNegative=1;
            absVal*=(-1);
        }

        if (lenNow+MAXLENINT>maxLen){
            newMaxLen = maxLen;
            while (lenNow+MAXLENINT> newMaxLen){
                newMaxLen+=MAXLENINT;
            }
            newStr = (char*)realloc(outStr, newMaxLen);
            if (newStr == NULL){
                pushBack(&tempD, val);
                while (!isEmpty(&tempD)){
                    tempVal=popBack(&tempD);
                    pushFront(d, tempVal);
                }
                free(outStr);
                return NULL;
            }
            outStr = newStr;
            maxLen = newMaxLen;
            
        }
        if (isNegative){
            outStr[lenNow++]='-';
        }
        numLen =0;
        if (absVal==0){
            numStr[numLen++]='0';
        }
        else{
            while (absVal>0){
                numStr[numLen++]=(char)('0'+(absVal%10));
                absVal/=10;
            }
            
        }
        for (i =numLen-1; i>=0; i--){
            outStr[lenNow++]=numStr[i];
        }
        outStr[lenNow++]= ' ';
        outStr[lenNow]='\0';
        pushBack(&tempD, val);       
    }

    while (!isEmpty(&tempD)){
        val = popBack(&tempD);
        pushFront(d, val);
    }
    return outStr;
    
    
}

