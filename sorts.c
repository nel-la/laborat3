#include <stdio.h>
#include "dequ.h"
#include "sorts.h"
#include <limits.h>

// пирамидальная сортировка


void TreeRebuild(Deq *d, int r){
    int v, i, j, pp, k, x;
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
        int left= INT_MAX;
        int right;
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
        right= INT_MAX;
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
    if (isEmpty(d)){
        return;
    }
    pushBack(d, INT_MAX);
    int lastP= -1;
    int i=0;
    int k;
    int x;
    Deq d3;
    makeDeq(&d3);
    while (1){
        int leftCh= 2*i+1;
        int foundIntMax =0;
        int exists=0;
        for (k=0; k<leftCh; k++){
            if (isEmpty(d)){
                foundIntMax = 1;
                break;
            }
            x=popFront(d);
            if (x==INT_MAX){
                pushFront(d, x);
                foundIntMax = 1;
                break;
            }
            pushBack(&d3, x);
        }

        if (!foundIntMax){
            x=popFront(d);
            if (x!=INT_MAX){
                exists=1;
            }
            pushFront(d, x);
        }

        while (!isEmpty(&d3)){
            x=popBack(&d3);
            pushFront(d, x);
        }
        if (!exists){
            break;
        }
        lastP=i;
        i++;
        
    }

    for (i=lastP; i>=0; i--){
        TreeRebuild(d, i);
    }

    while (1){
        int top=popFront(d);
        int lastIntMax;
        int last;
        if (top==INT_MAX){
            pushFront(d, top);
            break;
        }
        pushFront(&d3, top);
        lastIntMax= popBack(d);
        if (isEmpty(d)){
            break;
        }
        last =popBack(d);
        pushFront(d, last);
        pushBack(d, lastIntMax);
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
