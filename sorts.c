#include <stdio.h>
#include <limits.h>
#include "dequ.h"
#include "sorts.h"


// сортировка пузырьком

void bubbleSort(Deq *d){
    int done=1;
    int i;
    int a;
    int x;
    int b;
    int k;// todo: fix naming
    if (isEmpty(d)){
        return;
    }
    pushBack(d, INT_MAX);
    while (done){
        i=0;
        done = 0;
        while (1){
            k=0;
            while(k<i){
                x= popFront(d);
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


// пирамидальная сортировка


void TreeRebuild(Deq *d, int r){
    // todo: naming, INT_MAX as FLAG, loop reduce
    int v, i, j, pp, k, x;
    int left;
    int right;
    Deq d1;
    makeDeq(&d1);
    for (k=0; k<r; k++){
        if (isEmpty(d)){
            while(!isEmpty(&d1)){
                x = popBack(&d1);
                pushFront(d, x);
            }
            return;
        }
        x=popFront(d);

        if (x==INT_MAX){
            pushFront(d, x);
            while(!isEmpty(&d1)){
                x=popBack(&d1);
                pushFront(d, x);
            }
            return;
        }
        pushBack(&d1, x);
    }
    if (isEmpty(d)){
        while(!isEmpty(&d1)){
            x= popBack(&d1);
            pushFront(d, x);
        }
        return;
    }

    v=popFront(d);
    pushFront(d, v);
    while(!isEmpty(&d1)){
        x = popBack(&d1);
        pushFront(d, x);
    }
    if (v==INT_MAX){
        return;
    }
    i= r;
    j= 2*i+1;
    pp=0;
    while(pp==0){
        for (k=0; k<j; k++){
            if (isEmpty(d)){
                break;
            }
            x=popFront(d);
            if (x==INT_MAX){
                pushFront(d, x);
                while (!isEmpty(&d1)){
                    x=popBack(&d1);
                    pushFront(d, x);
                }
                break;
            }
            pushBack(&d1, x);
        }

        if (k<j){
            while(!isEmpty(&d1)){
                x=popBack(&d1);
                pushFront(d, x);
            }
            break;
        }
        if (isEmpty(d)){
            while(!isEmpty(&d1)){
                x=popBack(&d1);
                pushFront(d, x);
            }
            break;
        }
        left = popFront(d);
        if (left== INT_MAX){
            pushFront(d, left);
            while(!isEmpty(&d1)){
                x=popBack(&d1);
                pushFront(d, x);
            }
            break;
        }
        if (!isEmpty(d)){
            x=popFront(d);
            right = x;
            pushFront(d, x);
        }
        pushFront(d, left);
        while(!isEmpty(&d1)){
            x=popBack(&d1);
            pushFront(d, x);
        }
        if (right!=INT_MAX &&left<right){
            j++;
            left = right;
        }
        if (v>=left){
            pp=1;
        }
        else{
            for (k=0; k<i; k++){
                x=popFront(d);
                pushBack(&d1, x);
            }
            if (!isEmpty(d)){
                x=popFront(d);
            }
            pushFront(d, left);
            while(!isEmpty(&d1)){
                x=popBack(&d1);
                pushFront(d, x);
            }
            i=j;
            j=2*i+1;
        }
    }

    for (k=0; k<i; k++){
        x=popFront(d);
        pushBack(&d1, x);
    }
    if (!isEmpty(d)){
        x=popFront(d);
    }
    pushFront(d, v);

    while(!isEmpty(&d1)){
        x=popBack(&d1);
        pushFront(d, x);
    }
}


void TreeSort(Deq *d){
    int lastP= 0;
    int i=0;
    int x;
    int top;
    int last;
    Deq d2, d3;

    if (isEmpty(d)){
        return;
    }
    makeDeq(&d2);
    makeDeq(&d3);

    while (!isEmpty(d)){
        x= popFront(d);
        pushBack(&d2, x);
        lastP++;
        if(isEmpty(d)){
            break;
        }
        x = popBack(d);
        pushBack(&d3, x);
        lastP++;
    }
    lastP=lastP/2-1;
    while (!isEmpty(&d2)){
        x=popFront(&d2);
        pushBack(d, x);
    }
    while (!isEmpty(&d3)){
        x=popBack(&d3);
        pushBack(d, x);
    }
    pushBack(d, INT_MAX);

    for (i=lastP; i>=0; i--){
        TreeRebuild(d, i);
    }

    while (1){
        top=popFront(d);
        if (top==INT_MAX){
            pushFront(d, top);
            break;
        }
        pushFront(&d3, top);
        popBack(d);
        if (isEmpty(d)){
            break;
        }
        last =popBack(d);
        pushFront(d, last);
        pushBack(d, INT_MAX);
        TreeRebuild(d, 0);
    }
    if (!isEmpty(d)){
        x=popFront(d);
    }
    while (!isEmpty(&d3)){
        x=popFront(&d3);
        pushBack(d, x);
    }   
}
