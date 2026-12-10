#include <stdio.h>
#include "dequ.h"
#include "sorts.h"

// пирамидальная сортировка

void TreeRebuild(int r, int q){
    int v=getEl();
    for (int i=0; i<k; i++){
        pushBack(popFront());
    }
    popFront();
    pushFront(val);

    for (int i=0; i<n-k-1; i++){
        pushBack(popFront());
    }
}