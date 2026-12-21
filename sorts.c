#include <stdio.h>
#include <limits.h>
#include "dequ.h"
#include "sorts.h"


void roll(TDeq *d, TDeq *counterD, TDeq *savedD, TDeq *limDeq);
void copy(TDeq *dFrom, TDeq *dTo, TDeq *tempD);
void returnToD (TDeq *d, TDeq *savedD);
void setChild(TDeq *iDeq, TDeq *childDeq, TDeq *tempD);
void TreeRebuild(TDeq *d, TDeq *rDeq);

// сортировка пузырьком

void bubbleSort(TDeq *d){
    TDeq jCounter;
    TDeq savedD;
    TDeq limDeq;
    int bswapped;
    int nv1, nv2;
    int bdoneInner;

    if (isEmpty(d)){
        return;
    }
    makeDeq(&jCounter);
    makeDeq(&savedD);
    makeDeq(&limDeq);

    do {
        bswapped = 0;
        clearDeq(&jCounter);
        bdoneInner = 0;

        while (!bdoneInner){
            roll(d, &jCounter, &savedD, &limDeq);

            if (isEmpty(d)){
                returnToD(d, &savedD);
                bdoneInner = 1;
                break;
            }

            nv1 = popFront(d);
            if (isEmpty(d)){
                pushFront(d, nv1);
                returnToD(d, &savedD);
                bdoneInner = 1;
                break;
            }

            nv2 = popFront(d);

            if (nv1 > nv2){
                pushFront(d, nv1);
                pushFront(d, nv2);
                bswapped = 1;
            } else {
                pushFront(d, nv2);
                pushFront(d, nv1);
            }

            returnToD(d, &savedD);

            pushBack(&jCounter, 1);
        }
    } while (bswapped);

    clearDeq(&jCounter);
    clearDeq(&savedD);
    clearDeq(&limDeq);
}




// пирамидальная сортировка

void TreeSort(TDeq *d){
    int ntempVal;
    int ntopV;
    int nlastV;
    TDeq frontPartD;
    TDeq workD;
    TDeq zeroPosD;

    if (isEmpty(d)){
        return;
    }
    makeDeq(& frontPartD);
    makeDeq(&workD);

    while (!isEmpty(d)){
        ntempVal= popFront(d);
        pushBack(&frontPartD, ntempVal);
        if(isEmpty(d)){
            break;
        }
        ntempVal = popBack(d);
        pushBack(&workD, ntempVal);
    }
    while (!isEmpty(&frontPartD)){
        ntempVal=popFront(&frontPartD);
        pushBack(d, ntempVal);
    }
    while (!isEmpty(&workD)){
        ntempVal=popBack(&workD);
        pushBack(d, ntempVal);
        pushFront(&frontPartD, 1);
    }
    while (!isEmpty(&frontPartD)){
        ntempVal=popFront(&frontPartD);
        pushBack(&workD, ntempVal);
    }
    while (!isEmpty(&workD)){
        ntempVal=popFront(&workD);
        TreeRebuild(d, &workD);
    }
    makeDeq(&zeroPosD);
    while (1){
        ntopV=popFront(d);
        pushFront(&workD, ntopV);
        if (isEmpty(d)){
            break;
        }
        nlastV =popBack(d);
        pushFront(d, nlastV);
        TreeRebuild(d, &zeroPosD);
    }
    while (!isEmpty(&workD)){
        ntempVal=popFront(&workD);
        pushBack(d, ntempVal);
    }  
    clearDeq(&frontPartD);
    clearDeq(&workD);
    clearDeq(&zeroPosD); 
}



void roll(TDeq *d, TDeq *counterD, TDeq *savedD, TDeq *limDeq){
    int ntempVal;
    while (!isEmpty(counterD)){
        ntempVal=popFront(counterD);
        pushBack(limDeq, ntempVal);
        if (isEmpty(d)){
            break;
        }
        ntempVal= popFront(d);
        pushBack(savedD, ntempVal);
    }
    while (!isEmpty(limDeq)){
        ntempVal = popFront(limDeq);
        pushBack(counterD, ntempVal);
    }
}
void copy(TDeq *dFrom, TDeq *dTo, TDeq *tempD){
    int ntempVal;
    while (!isEmpty(dFrom)){
        ntempVal=popFront(dFrom);
        pushBack(dTo, ntempVal);
        pushBack(tempD, ntempVal);
    }
    while (!isEmpty(tempD)){
        ntempVal = popFront(tempD);
        pushBack(dFrom, ntempVal);
    }
}

void returnToD (TDeq *d, TDeq *savedD){
    int ntempVal;
    while (!isEmpty(savedD)){
        ntempVal=popBack(savedD);
        pushFront(d, ntempVal);
    }
}

void setChild(TDeq *iDeq, TDeq *childDeq, TDeq *tempD){
    int ntempVal;
    clearDeq(childDeq);
    while (!isEmpty(iDeq)){
        ntempVal = popFront(iDeq);
        pushBack(tempD, ntempVal);
        pushBack(childDeq, ntempVal);
        pushBack(childDeq, ntempVal);
    }
    while (!isEmpty(tempD)){
        ntempVal = popFront(tempD);
        pushBack(iDeq, ntempVal);
    }
    pushBack(childDeq, 1);
    
}



void TreeRebuild(TDeq *d, TDeq *rDeq){
    int nv;
    int ntempVal;
    int nleftVal;
    int nrightVal;
    int bfoundPlace;
    int bhasRight;
    TDeq savedD;
    TDeq limDeq;
    TDeq iDeq;
    TDeq childDeq;
    TDeq tempD;
    makeDeq(&savedD);
    makeDeq(&limDeq);
    makeDeq(&iDeq);
    makeDeq(&childDeq);
    makeDeq(&tempD);
    roll(d, rDeq, &savedD, &limDeq);
    if (isEmpty(d)){
        returnToD(d, &savedD);
        clearDeq(&savedD);
        clearDeq(&limDeq);
        clearDeq(&iDeq);
        clearDeq(&childDeq);
        clearDeq(&tempD);
        return;
    }
    nv=popFront(d);
    pushFront(d, nv);
    returnToD(d, &savedD);
    copy(rDeq, &iDeq, &tempD);
    setChild(&iDeq, &childDeq, &tempD);
    bfoundPlace= 0;
    while (bfoundPlace == 0){
        roll(d, &childDeq, &savedD, &limDeq);
        if (isEmpty(d)){
            returnToD(d, &savedD);
            break;
        }
        nleftVal = popFront(d);
        bhasRight = 0;
        nrightVal = 0;
        if (!isEmpty(d)){
            nrightVal=popFront(d);
            bhasRight = 1;
            pushFront(d, nrightVal);
        }
        pushFront(d, nleftVal);
        returnToD(d, &savedD);
        if (bhasRight && nleftVal < nrightVal){
            pushBack(&childDeq, 1);
            nleftVal = nrightVal;
        }
        if (nv>=nleftVal){
            bfoundPlace = 1;
        }
        else{
            roll(d, &iDeq, &savedD, &limDeq);
            if (!isEmpty(d)){
                ntempVal=popFront(d);
            }
            pushFront(d, nleftVal);
            returnToD(d, &savedD);
            clearDeq(&iDeq);
            copy(&childDeq, &iDeq, &tempD);
            setChild(&iDeq, &childDeq, &tempD);
        }
    }
    roll(d, &iDeq, &savedD, &limDeq);
    if (!isEmpty(d)){
        ntempVal= popFront(d);
    }
    pushFront(d, nv);
    returnToD(d, &savedD);
    clearDeq(&savedD);
    clearDeq(&limDeq);
    clearDeq(&iDeq);
    clearDeq(&childDeq);
    clearDeq(&tempD);
}


// void TreeRebuild(Deq *d, int r){
//     // todo: naming, INT_MAX as FLAG, loop reduce
//     int v, i, j, pp, k, x;
//     int left;
//     int right;
//     Deq d1;
//     makeDeq(&d1);
//     for (k=0; k<r; k++){
//         if (isEmpty(d)){
//             while(!isEmpty(&d1)){
//                 x = popBack(&d1);
//                 pushFront(d, x);
//             }
//             return;
//         }
//         x=popFront(d);

//         if (x==INT_MAX){
//             pushFront(d, x);
//             while(!isEmpty(&d1)){
//                 x=popBack(&d1);
//                 pushFront(d, x);
//             }
//             return;
//         }
//         pushBack(&d1, x);
//     }
//     if (isEmpty(d)){
//         while(!isEmpty(&d1)){
//             x= popBack(&d1);
//             pushFront(d, x);
//         }
//         return;
//     }

//     v=popFront(d);
//     pushFront(d, v);
//     while(!isEmpty(&d1)){
//         x = popBack(&d1);
//         pushFront(d, x);
//     }
//     if (v==INT_MAX){
//         return;
//     }
//     i= r;
//     j= 2*i+1;
//     pp=0;
//     while(pp==0){
//         for (k=0; k<j; k++){
//             if (isEmpty(d)){
//                 break;
//             }
//             x=popFront(d);
//             if (x==INT_MAX){
//                 pushFront(d, x);
//                 while (!isEmpty(&d1)){
//                     x=popBack(&d1);
//                     pushFront(d, x);
//                 }
//                 break;
//             }
//             pushBack(&d1, x);
//         }

//         if (k<j){
//             while(!isEmpty(&d1)){
//                 x=popBack(&d1);
//                 pushFront(d, x);
//             }
//             break;
//         }
//         if (isEmpty(d)){
//             while(!isEmpty(&d1)){
//                 x=popBack(&d1);
//                 pushFront(d, x);
//             }
//             break;
//         }
//         left = popFront(d);
//         if (left== INT_MAX){
//             pushFront(d, left);
//             while(!isEmpty(&d1)){
//                 x=popBack(&d1);
//                 pushFront(d, x);
//             }
//             break;
//         }
//         if (!isEmpty(d)){
//             x=popFront(d);
//             right = x;
//             pushFront(d, x);
//         }
//         pushFront(d, left);
//         while(!isEmpty(&d1)){
//             x=popBack(&d1);
//             pushFront(d, x);
//         }
//         if (right!=INT_MAX &&left<right){
//             j++;
//             left = right;
//         }
//         if (v>=left){
//             pp=1;
//         }
//         else{
//             for (k=0; k<i; k++){
//                 x=popFront(d);
//                 pushBack(&d1, x);
//             }
//             if (!isEmpty(d)){
//                 x=popFront(d);
//             }
//             pushFront(d, left);
//             while(!isEmpty(&d1)){
//                 x=popBack(&d1);
//                 pushFront(d, x);
//             }
//             i=j;
//             j=2*i+1;
//         }
//     }

//     for (k=0; k<i; k++){
//         x=popFront(d);
//         pushBack(&d1, x);
//     }
//     if (!isEmpty(d)){
//         x=popFront(d);
//     }
//     pushFront(d, v);

//     while(!isEmpty(&d1)){
//         x=popBack(&d1);
//         pushFront(d, x);
//     }
// }


// void TreeSort(Deq *d){
//     int lastP= 0;
//     int i=0;
//     int x;
//     int top;
//     int last;
//     Deq d2, d3;

//     if (isEmpty(d)){
//         return;
//     }
//     makeDeq(&d2);
//     makeDeq(&d3);

//     while (!isEmpty(d)){
//         x= popFront(d);
//         pushBack(&d2, x);
//         lastP++;
//         if(isEmpty(d)){
//             break;
//         }
//         x = popBack(d);
//         pushBack(&d3, x);
//         lastP++;
//     }
//     lastP=lastP/2-1;
//     while (!isEmpty(&d2)){
//         x=popFront(&d2);
//         pushBack(d, x);
//     }
//     while (!isEmpty(&d3)){
//         x=popBack(&d3);
//         pushBack(d, x);
//     }
//     pushBack(d, INT_MAX);

//     for (i=lastP; i>=0; i--){
//         TreeRebuild(d, i);
//     }

//     while (1){
//         top=popFront(d);
//         if (top==INT_MAX){
//             pushFront(d, top);
//             break;
//         }
//         pushFront(&d3, top);
//         popBack(d);
//         if (isEmpty(d)){
//             break;
//         }
//         last =popBack(d);
//         pushFront(d, last);
//         pushBack(d, INT_MAX);
//         TreeRebuild(d, 0);
//     }
//     if (!isEmpty(d)){
//         x=popFront(d);
//     }
//     while (!isEmpty(&d3)){
//         x=popFront(&d3);
//         pushBack(d, x);
//     }   
// }
