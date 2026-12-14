#include <stdio.h>
#include<Windows.h>

#include "dequ.h"
#include "sortf.h"
#include "sorts.h"

int go_on_or_end();
int vvod();

int main(int argc, char *argv[]){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    if (argc !=2){
        printf("Ввели неправильно\n");
        return 1;
    }
    while (1){
        Deq d;
        makeDeq(&d);
        printf("Введите числа для дека:\n");
        vvod();
        toFile(argv[1], "w");
        //bubbleSort();
        heapSort();
        toFile(argv[1], "a");

        int prod = go_on_or_end();
        if (prod == 0){
            break;
        }
    }
    return 0;
}

int go_on_or_end(){
    printf("Если Вы хотите ввести числа заново, введите 1,\nесли хотите завершить программу, введите 0 либо что-то другое\n");
        int prod;
        int right_or_not= scanf("%d", &prod);
        if (right_or_not == 0){
            scanf("%*[^\n]");
            scanf("%*c");
            return 0;
        }


        if (prod!=1){
            return 0;
        }
        else{
            return 1;
        }
}

int vvod(){
    int k=0;
    int now=0;
    char nex;

    while (1){
        int res= scanf("%d%c", &now, &nex);

        if (res==0){
            scanf("%*[^n]");
            scanf("%*c");
            break;
        }

        pushBack(now);
        k++;

        if (nex =='\n' || res == 1){
            break;
        }
    }
    if (k==0){
        return -1;
    }
    return k;
}
