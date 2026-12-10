#include <stdio.h>
#include "dequ.h"
#include "sorts.h"

// пирамидальная сортировка

void TreeRebuild(int r, int q){
    int v=getEl(r);
    int i=r;
    int j=2*i +1;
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

void heapSort(){
    int n= knowSize();
    if (n<=1){
        return;
    }
    for (int i= n/2 -1; i>=0; i--){
        TreeRebuild(i, n-1);
    }

    for (int i=n-1; i>0; i--){
        int root=getEl(0);
        int last=getEl(i);
        doNewEl(0, last);
        doNewEl(i, root);
        TreeRebuild(0, i-1);

    }
}