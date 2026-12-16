#include <stdio.h>
#include<Windows.h>
#include "dequ.h"
#include "sorts.h"
#define MAXLENSTR 12000

int vvod(Deq *d);

int main(int argc, char *argv[]){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int prod;
    int right_or_not;
    int whichSort;
    int choseSort;
    int isPred=0;
    char *prevInput=NULL;
    char *prevSorted;
    char *filename;
    if (argc !=2 &&  argc != 3){
        printf("Ввели неправильно\n");
        return 1;
    }
    else if (argc == 2){
        filename==argv[1];
    }
    else{
        if (strcmp(argv[1], "--file")){
            filename = argv[2];
            isPred=1;
        }
        else{
            printf("Ввели неправильно\n");
            return 1;
        }
    }
    Deq dq;
    makeDeq(&dq);
    while (1){
        // if (*prevInput==NULL){
        //     printf("Невозможно вывести предудущий дек\n");
        // }
        else if (isPred==1){
            //printf("Предыдущий введённый дек:\n%s\n", prevInput);
            //printf("Предыдущий отсортированный дек:\n%s\n", prevSorted);
        }

        printf("Введите числа для дека:\n");
        vvod(&dq);

        //prevInput = toStr(&dq);

        toFile(&dq, *filename, "w");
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

        prevSorted = toStr(&dq);

        toFile(&dq, *filename, "a");
        printf("Отсортированный дек:\n%s\n", prevSorted);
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
