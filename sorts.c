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
            while(!=isEmpty(&d1)){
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
    
}

// void TreeRebuild(int r, int q){
//     int v=getEl(r);
//     int i=r;
//     int j=2*i +1;
//     int pp=0;

//     while(j<=q && pp==0){
//         if (j<q){
//             if (getEl(j)<getEl(j+1)){
//                 j++;
//             }
//         }
//         if (v>=getEl(j)){
//             pp=1;
//         }
//         else{
//             doNewEl(i, getEl(j));
//             i=j;
//             j=2*i+1;
//         }
//     }
//     doNewEl(i, v);
// }

// void TreeSort(){
//     //int n= knowSize();
//     if (n<=1){
//         return;
//     }
//     for (int i= n/2 -1; i>=0; i--){
//         TreeRebuild(i, n-1);
//     }

//     for (int i=n-1; i>0; i--){
//         int root=getEl(0);
//         int last=getEl(i);
//         doNewEl(0, last);
//         doNewEl(i, root);
//         TreeRebuild(0, i-1);

//     }
// }