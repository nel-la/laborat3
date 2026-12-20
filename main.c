#include <stdio.h>
#include<Windows.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include "dequ.h"
#include "sorts.h"
#include "benchmark.h"

int input(Deq *d);//todo: no translit done

int main(int argc, char *argv[]){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int prod;
    int right_or_not;
    int whichSort;
    int choseSort;
    int isPred=0;
    char *prevInput=NULL;
    char *prevSorted = NULL;
    char *filename=NULL;
    char *sortedStr= NULL;

    int doBench=0;
    for (int i=1; i< argc; i++){
        if (strcmp(argv[i], "--benchmark")==0){
            doBench=1;
        }
        else if (strcmp(argv[i], "--file")==0){
            if (i+1>= argc){
                printf("Ошибка! Должно быть имя файла\n");
                return 1;
            }
            filename=argv[i+1];
            i++;
            isPred = 1;
        }
        else if (argv[i][0]== '-'){
            printf("Ошибка! Неизвестный флаг\n");
            return 1;
        }
        else{
            if (filename == NULL){
                filename =argv[i];
            }
            else{
                printf("Ошибка! Лишний аргумент\n");
                return 1;
            }
            
        }

    }

    if (doBench){
        runBenchmark();
        return 0;
    }
    if (filename ==NULL){
        printf("Ошибка! Не указан файл\n");
        return 1;
    }

    Deq dq;
    makeDeq(&dq);
    while (1){
        if (isPred==1){
            if (prevInput==NULL){
                printf("Невозможно вывести предыдущий дек\n");
            }
            else{
                printf("Предыдущий введённый дек:\n%s\n", prevInput);
                printf("Предыдущий отсортированный дек:\n%s\n", prevSorted);
            }
        }

        printf("Введите числа для дека:\n");
        input(&dq);

        if (isPred){
            free(prevInput);
            prevInput=toStr(&dq);
            if (prevInput == NULL){
                printf("Ошибка! (Памяти)\n");
                clearDeq(&dq);
                free(prevSorted);
                return 1;
            }
        }
        toFile(&dq, filename, "w");

        printf("Выберите сортировку:\nВведите 1, если хотите пузырьковую\nи 0 или что-то другое, если хотите пирамидальную\n");
        whichSort = 0;
        choseSort=scanf("%d", &whichSort);
        scanf("%*[^\n]");
        scanf("%*c");
        if (choseSort==1 && whichSort==1){
            bubbleSort(&dq);
        }
        else{
            TreeSort(&dq);
        }
        sortedStr= toStr(&dq);
        if (sortedStr==NULL){
            printf("Ошибка! (Памяти)\n");
            clearDeq(&dq);
            free(prevInput);
            free(prevSorted);
            return 1;
        }
        printf("Отсортированный дек:\n%s\n", sortedStr);
        if (isPred){
            free(prevSorted);
            prevSorted= sortedStr;
        }
        else{
            free(sortedStr);
        }



        toFile(&dq, filename, "a");
    
        printf("Если Вы хотите ввести числа заново, введите 1,\nесли хотите завершить программу, введите 0 либо что-то другое\n");
        prod = 0;
        right_or_not= scanf("%d", &prod);
        scanf("%*[^\n]");
        scanf("%*c");
        if (right_or_not==0 || prod!=1){
            break;
        }
        clearDeq(&dq);
    }
    clearDeq(&dq);
    free (prevInput);
    free(prevSorted);
    return 0;
}

int input(Deq *d){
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

        if (res == 1 ||nex =='\n'){
            break;
        }
    }
    if (k==0){
        return -1;
    }
    return k;
}
