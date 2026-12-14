#include <stdio.h>
#include <limits.h>
#include "dequ.h"
#include "sortf.h"
#include "sorts.h"


// сортировка пузырьком


void bubbleSort(Deq *d){
    int done=1;
    if (isEmpty(d)){
        return;
    }
    pushBack(d, INT_MAX);
    while (done){
        int i=0;
        done = 0;
        while (1){
            int a;
            int b;
            int k=0;
            while(k<i){
                int x= popFront(d);
                pushBack(d, x);
                k++;
            }
            a=popFront(d);
            b=popFront(d);

            if (b==INT_MAX){
                pushFront(d, b);
                pushFront(d, a);
                k=0;
                while(k<i){
                    int x=popBack(d);
                    pushFront(d, x);
                    k++;
                }
                break;
            }

            if (a>b){
                pushFront(d, a);
                pushFront(d, b);
                done = 1;
            }
            else{
                pushFront(d, b);
                pushFront(d, a);
            }

            k=0;
            while (k<i){
                int x=popBack(d);
                pushFront(d, x);
                k++;
            }
            i++;
        }
    }
    popBack(d);
}