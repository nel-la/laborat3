#include <stdio.h>
#include<Windows.h>
#include "dequ.h"
#include "sorts.h"

int vvod(Deq *d);

int main(int argc, char *argv[]){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int prod;
    int right_or_not;
    int whichSort;
    int choseSort;
    if (argc !=2 &&  argc != 3){
        printf("Ввели неправильно\n");
        return 1;
    }
    else if (argc == 2){}
    Deq dq;
    makeDeq(&dq);
    while (1){
        printf("Введите числа для дека:\n");
        vvod(&dq);
        toFile(&dq, argv[1], "w");
        printf("Выберите сортировку:\nВведите 1, если хотите пузырьковую\nи 0 или что-то другое, если хотите пирамидальную\n");
        choseSort=scanf("%d", &whichSort);
        scanf("%*[^\n]");
        scanf("%*c");
        if (choseSort==1 && whichSort==1){
            bubbleSort(&dq);
        }
        else{
            TreeSort(&dq);
        }
        toFile(&dq, argv[1], "a");

        printf("Если Вы хотите ввести числа заново, введите 1,\nесли хотите завершить программу, введите 0 либо что-то другое\n");
        right_or_not= scanf("%d", &prod);
        scanf("%*[^\n]");
        scanf("%*c");
        if (right_or_not==0 || prod!=1){
            break;
        }
    }
    return 0;
}

int vvod(Deq *d){
    int k=0;
    int now=0;
    int res;
    char nex;

    while (1){
        res= scanf("%d%c", &now, &nex);

        if (res==0){
            scanf("%*[^\n]");
            scanf("%*c");
            break;
        }
        if (now==INT_MAX){
            break;
        }

        pushBack(d, now);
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
