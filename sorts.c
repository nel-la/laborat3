#include <stdio.h>
#include "dequ.h"
#include "sorts.h"

// пирамидальная сортировка

void TreeRebuild(int r, int q){
    int v=getEl();
    int i=r;
    int j=2*i +q;
    int pp=0;

    while(j<=q && pp==0){
        if (j<q){
            if (getEl(j)<getEl(j+1)){
                j++;
            }
        }
        if (v>=getEl(j)){
            pp=1;
        }
        else{
            doNewEl(i, getEl(j));
            i=j;
            j=2*i+1;
        }
    }
    doNewEl(i, v);
}