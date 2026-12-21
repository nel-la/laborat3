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
void fillRandom(TDeq *pd, int n){
    int nval;
    for (int i=0; i<n; i++){
        nval =(int)((((long long)rand()<<15)+rand()) % 1000000);
        pushBack(pd, nval);
    }
}

void runBenchmark(){
    int nminSize = 5;
    int nmaxSize = 50;
    int nstep = 3;
    int nrepeats = 15;
    double bubbleTotal;
    double heapTotal;
    double t0;
    double t1;
    int tempVal;
    double timeBub;
    double timeHeap;
    TDeq d0, d1, d2;
    srand ((unsigned)time(NULL));
    FILE *fp = fopen("sortRes.csv", "w");
    if (!fp){
        printf("Не удалось открыть sortRes.csv\n");
        return;
    }
    fprintf(fp, "size,bubble,heap\n");
    fflush(stdout);

    for (int n=nminSize; n<=nmaxSize; n+=nstep){
        bubbleTotal=0.0;
        heapTotal = 0.0;
        for (int r=0; r<nrepeats; r++){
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
        timeBub=bubbleTotal/nrepeats;
        timeHeap= heapTotal/nrepeats;
        fprintf(fp, "%d,%.9f,%.9f\n", n, timeBub, timeHeap);
        fflush(stdout);
    }
    fclose(fp);
    printf("Всё\n");
}