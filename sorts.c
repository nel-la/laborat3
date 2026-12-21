#include <stdio.h>
#include <limits.h>
#include "dequ.h"
#include "sorts.h"


void roll(Deq *d, Deq *counter, Deq *savedD, Deq *limDeq);
void copy(Deq *dFrom, Deq *dTo, Deq *tempD);
void returnToD (Deq *d, Deq *savedD);
void setChild(Deq *iDeq, Deq *childDeq, Deq *tempD);
void TreeRebuild(Deq *d, Deq *rDeq);

// сортировка пузырьком

void bubbleSort(Deq *d){
    Deq jCounter;
    Deq savedD;
    Deq limDeq;
    int swapped;
    int v1, v2;
    int doneInner;

    if (isEmpty(d)){
        return;
    }
    makeDeq(&jCounter);
    makeDeq(&savedD);
    makeDeq(&limDeq);

    do {
        swapped = 0;
        clearDeq(&jCounter);
        doneInner = 0;

        while (!doneInner){
            roll(d, &jCounter, &savedD, &limDeq);

            if (isEmpty(d)){
                returnToD(d, &savedD);
                doneInner = 1;
                break;
            }

            v1 = popFront(d);
            if (isEmpty(d)){
                pushFront(d, v1);
                returnToD(d, &savedD);
                doneInner = 1;
                break;
            }

            v2 = popFront(d);

            if (v1 > v2){
                pushFront(d, v1);
                pushFront(d, v2);
                swapped = 1;
            } else {
                pushFront(d, v2);
                pushFront(d, v1);
            }

            returnToD(d, &savedD);

            pushBack(&jCounter, 1);
        }
    } while (swapped);

    clearDeq(&jCounter);
    clearDeq(&savedD);
    clearDeq(&limDeq);
}




// пирамидальная сортировка

void TreeSort(Deq *d){
    int tempVal;
    int topV;
    int lastV;
    Deq frontPartD;
    Deq workD;
    Deq zeroPosD;

    if (isEmpty(d)){
        return;
    }
    makeDeq(& frontPartD);
    makeDeq(&workD);

    while (!isEmpty(d)){
        tempVal= popFront(d);
        pushBack(&frontPartD, tempVal);
        if(isEmpty(d)){
            break;
        }
        tempVal = popBack(d);
        pushBack(&workD, tempVal);
    }
    while (!isEmpty(&frontPartD)){
        tempVal=popFront(&frontPartD);
        pushBack(d, tempVal);
    }
    while (!isEmpty(&workD)){
        tempVal=popBack(&workD);
        pushBack(d, tempVal);
        pushFront(&frontPartD, 1);
    }
    while (!isEmpty(&frontPartD)){
        tempVal=popFront(&frontPartD);
        pushBack(&workD, tempVal);
    }
    while (!isEmpty(&workD)){
        tempVal=popFront(&workD);
        TreeRebuild(d, &workD);
    }
    makeDeq(&zeroPosD);
    while (1){
        topV=popFront(d);
        pushFront(&workD, topV);
        if (isEmpty(d)){
            break;
        }
        lastV =popBack(d);
        pushFront(d, lastV);
        TreeRebuild(d, &zeroPosD);
    }
    while (!isEmpty(&workD)){
        tempVal=popFront(&workD);
        pushBack(d, tempVal);
    }  
    clearDeq(&frontPartD);
    clearDeq(&workD);
    clearDeq(&zeroPosD); 
}



void roll(Deq *d, Deq *counter, Deq *savedD, Deq *limDeq){
    int tempVal;
    while (!isEmpty(counter)){
        tempVal=popFront(counter);
        pushBack(limDeq, tempVal);
        if (isEmpty(d)){
            break;
        }
        tempVal= popFront(d);
        pushBack(savedD, tempVal);
    }
    while (!isEmpty(limDeq)){
        tempVal = popFront(limDeq);
        pushBack(counter, tempVal);
    }
}
void copy(Deq *dFrom, Deq *dTo, Deq *tempD){
    int tempVal;
    while (!isEmpty(dFrom)){
        tempVal=popFront(dFrom);
        pushBack(dTo, tempVal);
        pushBack(tempD, tempVal);
    }
    while (!isEmpty(tempD)){
        tempVal = popFront(tempD);
        pushBack(dFrom, tempVal);
    }
}

void returnToD (Deq *d, Deq *savedD){
    int tempVal;
    while (!isEmpty(savedD)){
        tempVal=popBack(savedD);
        pushFront(d, tempVal);
    }
}

void setChild(Deq *iDeq, Deq *childDeq, Deq *tempD){
    int tempVal;
    clearDeq(childDeq);
    while (!isEmpty(iDeq)){
        tempVal = popFront(iDeq);
        pushBack(tempD, tempVal);
        pushBack(childDeq, tempVal);
        pushBack(childDeq, tempVal);
    }
    while (!isEmpty(tempD)){
        tempVal = popFront(tempD);
        pushBack(iDeq, tempVal);
    }
    pushBack(childDeq, 1);
    
}



void TreeRebuild(Deq *d, Deq *rDeq){
    int v;
    int tempVal;
    int leftVal;
    int rightVal;
    int foundPlace;
    int hasRight;
    Deq savedD;
    Deq limDeq;
    Deq iDeq;
    Deq childDeq;
    Deq tempD;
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
    v=popFront(d);
    pushFront(d, v);
    returnToD(d, &savedD);
    copy(rDeq, &iDeq, &tempD);
    setChild(&iDeq, &childDeq, &tempD);
    foundPlace= 0;
    while (foundPlace == 0){
        roll(d, &childDeq, &savedD, &limDeq);
        if (isEmpty(d)){
            returnToD(d, &savedD);
            break;
        }
        leftVal = popFront(d);
        hasRight = 0;
        rightVal = 0;
        if (!isEmpty(d)){
            rightVal=popFront(d);
            hasRight = 1;
            pushFront(d, rightVal);
        }
        pushFront(d, leftVal);
        returnToD(d, &savedD);
        if (hasRight && leftVal < rightVal){
            pushBack(&childDeq, 1);
            leftVal = rightVal;
        }
        if (v>=leftVal){
            foundPlace = 1;
        }
        else{
            roll(d, &iDeq, &savedD, &limDeq);
            if (!isEmpty(d)){
                tempVal=popFront(d);
            }
            pushFront(d, leftVal);
            returnToD(d, &savedD);
            clearDeq(&iDeq);
            copy(&childDeq, &iDeq, &tempD);
            setChild(&iDeq, &childDeq, &tempD);
        }
    }
    roll(d, &iDeq, &savedD, &limDeq);
    if (!isEmpty(d)){
        tempVal= popFront(d);
    }
    pushFront(d, v);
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
