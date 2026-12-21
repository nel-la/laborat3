#include <stdio.h>
#include<Windows.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include "dequ.h"
#include "sorts.h"
#include "benchmark.h"

int input(TDeq *pd);//todo: no translit done

int main(int argc, char *argv[]){
    // SetConsoleCP(65001);
    // SetConsoleOutputCP(65001);
    int nprod;
    int bright_or_not;
    int nwhichSort;
    int nchoseSort;
    int bisPred=0;
    char *szprevInput=NULL;
    char *szprevSorted = NULL;
    char *szfilename=NULL;
    char *szsortedStr= NULL;
    int bdoBench=0;
    TDeq dq;
    for (int i=1; i< argc; i++){
        if (strcmp(argv[i], "--benchmark")==0){
            bdoBench=1;
        }
        else if (strcmp(argv[i], "--file")==0){
            if (i+1>= argc){
                printf("Ошибка! Должно быть имя файла\n");
                return 1;
            }
            szfilename=argv[i+1];
            i++;
            bisPred = 1;
        }
        else if (argv[i][0]== '-'){
            printf("Ошибка! Неизвестный флаг\n");
            return 1;
        }
        else{
            if (szfilename == NULL){
                szfilename =argv[i];
            }
            else{
                printf("Ошибка! Лишний аргумент\n");
                return 1;
            }
            
        }

    }

    if (bdoBench){
        runBenchmark();
        return 0;
    }
    if (szfilename ==NULL){
        printf("Ошибка! Не указан файл\n");
        return 1;
    }
    makeDeq(&dq);
    while (1){
        if (bisPred==1){
            if (szprevInput==NULL){
                printf("Невозможно вывести предыдущий дек\n");
            }
            else{
                printf("Предыдущий введённый дек:\n%s\n", szprevInput);
                printf("Предыдущий отсортированный дек:\n%s\n", szprevSorted);
            }
        }

        printf("Введите числа для дека:\n");
        input(&dq);

        if (bisPred){
            free(szprevInput);
            szprevInput=toStr(&dq);
            if (szprevInput == NULL){
                printf("Ошибка! (Памяти)\n");
                clearDeq(&dq);
                free(szprevSorted);
                return 1;
            }
        }
        toFile(&dq, szfilename, "w");

        printf("Выберите сортировку:\nВведите 1, если хотите пузырьковую\nи 0 или что-то другое, если хотите пирамидальную\n");
        nwhichSort = 0;
        nchoseSort=scanf("%d", &nwhichSort);
        scanf("%*[^\n]");
        scanf("%*c");
        if (nchoseSort==1 && nwhichSort==1){
            bubbleSort(&dq);
        }
        else{
            TreeSort(&dq);
        }
        szsortedStr= toStr(&dq);
        if (szsortedStr==NULL){
            printf("Ошибка! (Памяти)\n");
            clearDeq(&dq);
            free(szprevInput);
            free(szprevSorted);
            return 1;
        }
        printf("Отсортированный дек:\n%s\n", szsortedStr);
        if (bisPred){
            free(szprevSorted);
            szprevSorted= szsortedStr;
        }
        else{
            free(szsortedStr);
        }



        toFile(&dq, szfilename, "a");
    
        printf("Если Вы хотите ввести числа заново, введите 1,\nесли хотите завершить программу, введите 0 либо что-то другое\n");
        nprod = 0;
        bright_or_not= scanf("%d", &nprod);
        scanf("%*[^\n]");
        scanf("%*c");
        if (bright_or_not==0 || nprod!=1){
            break;
        }
        clearDeq(&dq);
    }
    clearDeq(&dq);
    free (szprevInput);
    free(szprevSorted);
    return 0;
}

int input(TDeq *d){
    int bk=0;
    int nnow=0;
    int nres;
    char snex;

    while (1){
        nres= scanf("%d%c", &nnow, &snex);

        if (nres==0){
            scanf("%*[^\n]");
            scanf("%*c");
            break;
        }

        pushBack(d, nnow);
        bk=1;

        if (nres == 1 || snex =='\n'){
            break;
        }
    }
    if (bk==0){
        return -1;
    }
    return bk;
}
