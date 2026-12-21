#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "dequ.h"
#define MAXLENINT 13
#define MAXLENZERO 16
//#define 


int isEmpty(TDeq *pd){
    return pd->BegL == NULL;
}

void makeDeq(TDeq *pd){
    pd->BegL = NULL;
    pd->EndL = NULL;
}


void clearDeq(TDeq *pd){
    while (!isEmpty(pd)){
        popFront(pd);
    }
    makeDeq(pd); 
}

void pushFront(TDeq *pd, int nvalue){
    TElem *p = (TElem *)malloc(sizeof(TElem));
    p->inf = nvalue;
    p->prev = NULL;
    p->next = pd->BegL;

    if (isEmpty(pd)){
        pd->EndL=p;
    }
    else{
        pd->BegL->prev = p;
    }
    pd->BegL= p;
}

void pushBack(TDeq *pd, int nvalue){
    TElem *p = (TElem *)malloc(sizeof(TElem));
    p->inf = nvalue;
    p-> next = NULL;
    p-> prev = pd->EndL;

    if (isEmpty(d)){
        pd->BegL = p;
    }
    else{
        pd->EndL->next = p;
    }
    pd->EndL = p;
}

int popFront(TDeq *pd){
    TElem *p = pd->BegL;
    int nvalue = p->inf;
    pd->BegL = p->next;
    if (pd->BegL !=NULL){
        pd->BegL->prev= NULL;
    }
    else{
        pd->EndL = NULL;
    }
    free(p);
    return nvalue;
}

int popBack(TDeq *pd){
    TElem *p = pd->EndL;
    int nvalue = p->inf;
    pd->EndL= p->prev;
    if (pd->EndL!=NULL){
        pd->EndL->next = NULL;
    } else{
        pd->BegL = NULL;
    }
    free(p);
    return nvalue;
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

int setEl(TDeq *pd, int ind, int newVal){
    int i=0;
    int ntempRemov;
    if (isEmpty(pd)){
        return 1; // ош
    }
    while (i<ind && !isEmpty(pd)){
        ntempRemov=popFront(pd);
        pushBack(pd, ntempRemov);
        i++;
    }
    if (i<ind || isEmpty(pd)){
        while ((i>0)){
            ntempRemov=popBack(pd);
            pushFront(pd, ntempRemov);
            i--;
        }
        return 1;
    }
    popFront(pd);
    pushFront(pd, newVal);
    while (i>0){
        ntempRemov=popBack(pd);
        pushFront(pd, ntempRemov);
        i--;
    }
    return 0;
}



void toFile(TDeq *pd, char *szmyfile, char *Mode){
    int ntemp;
    FILE *fp= fopen(szmyfile, Mode);
    TDeq TempD;
    makeDeq(&TempD);
    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }
    while (!isEmpty(pd)){
        ntemp=popFront(pd);
        fprintf(fp, "%d ", ntemp);
        pushBack(&TempD, ntemp);
    }
    while (!isEmpty(&TempD)){
        ntemp=popFront(&TempD);
        pushBack(pd, ntemp);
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

char* toStr(TDeq *pd){
    TDeq tempD;
    int nval;
    int nabsVal;
    int bisNegative=0;
    int nmaxLen=MAXLENZERO;
    int newMaxLen;
    int nlenNow=0;
//
    int tempVal;
    int numLen;
    int i;
    char *szoutStr = (char*)malloc(nmaxLen);
    char *sznewStr;
    char numStr[16];
    if (szoutStr==NULL){
        return NULL;
    }
    szoutStr[0]='\0';
    makeDeq(&tempD);

    while (!isEmpty(pd)){
        nval=popFront(pd);
        nabsVal=nval;
        bisNegative = 0;
        if (nabsVal<0){
            bisNegative=1;
            nabsVal*=(-1);
        }

        if (nlenNow+MAXLENINT>nmaxLen){
            newMaxLen = nmaxLen;
            while (nlenNow+MAXLENINT> newMaxLen){
                newMaxLen+=MAXLENINT;
            }
            sznewStr = (char*)realloc(szoutStr, newMaxLen);
            if (sznewStr == NULL){
                pushBack(&tempD, nval);
                while (!isEmpty(&tempD)){
                    tempVal=popBack(&tempD);
                    pushFront(pd, tempVal);
                }
                free(szoutStr);
                return NULL;
            }
            szoutStr = sznewStr;
            nmaxLen = newMaxLen;
            
        }
        if (bisNegative){
            szoutStr[nlenNow++]='-';
        }
        numLen =0;
        if (nabsVal==0){
            numStr[numLen++]='0';
        }
        else{
            while (nabsVal>0){
                numStr[numLen++]=(char)('0'+(nabsVal%10));
                nabsVal/=10;
            }
            
        }
        for (i =numLen-1; i>=0; i--){
            szoutStr[nlenNow++]=numStr[i];
        }
        szoutStr[nlenNow++]= ' ';
        szoutStr[nlenNow]='\0';
        pushBack(&tempD, nval);       
    }

    while (!isEmpty(&tempD)){
        nval = popBack(&tempD);
        pushFront(pd, nval);
    }
    return szoutStr;
    
    
}

