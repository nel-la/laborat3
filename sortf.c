#include <stdio.h>
#include "dequ.h"
#include "sortf.h"
#include "sorts.h"

// сортировка пузырьком


void bubbleSort(){

    int n=0;
    Elem *start = startE();
    Elem *p =start;
    while (p!=NULL){
        n++;
        p= p->next;
    }
    if (n<=1){
        return;
    }

    for (int i=0; i<n-1; i++){
        int ndone=0;
        int a= popFront();
        int b = popFront();
        int bub;

        if (a>b){
            pushBack(b);
            bub=a;
            ndone=1;
        }
        else{
            pushBack(a);
            bub = b;
        }

        for (int j=0; j<n-2; j++){
            int next=popFront();
            if (bub>next){
                pushBack(next);
                ndone=1;
            }
            else{
                pushBack(bub);
                bub = next;
            }
        }
        pushBack(bub);
        if (ndone==0){
            break;
        }
    }
}