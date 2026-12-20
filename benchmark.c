#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// #include <Windows.h>
#include "dequ.h"
#include "sorts.h"
#include "benchmark.h"
// double getTime(){
//     return (double)clock()/(double)CLOCKS_PER_SEC;
// }

double getTime() {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}
void fillRandom(Deq *d, int n){
    int val;
    for (int i=0; i<n; i++){
        val =(int)((((long long)rand()<<15)+rand()) % 1000000);
        pushBack(d, val);
    }
}

void runBenchmark(){
    int minSize = 150;
    int maxSize = 500;
    int step = 7;
    int repeats = 4;
    double bubbleTotal;
    double heapTotal;
    double t0;
    double t1;
    int tempVal;
    double timeBub;
    double timeHeap;
    Deq d0, d1, d2;
    srand ((unsigned)time(NULL));
    FILE *fp = fopen("sortRes.csv", "w");
    if (!fp){
        printf("Не удалось открыть sortRes.csv\n");
        return;
    }
    fprintf(fp, "size,bubble,heap\n");
    fflush(stdout);

    for (int n=minSize; n<=maxSize; n+=step){
        bubbleTotal=0.0;
        heapTotal = 0.0;
        for (int r=0; r<repeats; r++){
            makeDeq(&d0);
            makeDeq(&d1);
            makeDeq(&d2);
            fillRandom(&d0, n);
            while (!isEmpty(&d0)){
                tempVal = popFront(&d0);
                pushBack(&d1, tempVal);
                pushBack(&d2, tempVal);
            }
            
            t0=getTime();
            bubbleSort(&d1);
            t1=getTime();
            bubbleTotal+=(t1-t0);
            clearDeq(&d1);

            t0=getTime();
            TreeSort(&d2);
            t1=getTime();
            heapTotal+=(t1-t0);
            clearDeq(&d2);
        }
        timeBub=bubbleTotal/repeats;
        timeHeap= heapTotal/repeats;
        fprintf(fp, "%d,%.9f,%.9f\n", n, timeBub, timeHeap);
        fflush(stdout);
    }
    fclose(fp);
    printf("Всё\n");
}