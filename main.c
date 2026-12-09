#include <stdio.h>
#include<Windows.h>

#include "dequ.h"

int go_on_or_end();
int vvod();
int vvod1();
void toFile(char *myfile);

int main(int argc, char *argv[]){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    if (argc !=2){
        printf("Ввели неправильно\n");
        return 1;
    }
    while (1){
        vvod();

        toFile(argv[1]);

        int prod = go_on_or_end();
        if (prod == 0){
            break;
        }
    }
    return 0;

}

int go_on_or_end(){
    printf("Если Вы хотите ввести числа заново, введите 1,\n если хотите завершить программу, введите 0 либо что-то другое\n");
        int prod = vvod1();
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

    while (1){  // max разм ввода изменить потом
        int res= scanf(%d%c, &now, &nex);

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

int vvod1(){
    int vvvod;
    char str[100];
    int k=0;
    while(k<1 && scanf("%d", &vvvod)!=0){
        k+=1;
    }
    if (k== 1){
        return vvvod;
    }
    if (scanf(" %[^\n]", str)==1){
        return -1;
    }
    return vvvod;
}

void toFile(char *myfile){
    FILE *fp= fopen(myfile, "w");

    if (fp == NULL){
        printf("Файл не открывается\n");
        return;
    }
    Elem *p=BegL;
    while (p!= NULL){
        fprintf(fp, "%d", p->inf);
        p = p->next;
    }
    if (ferror(fp)){
        printf("Была ошибка\n");
    }

    if (fclose(fp)!=0){
        printf("Ошибка!\n");
    }
    else{
        printf("Всё записалось в файл\n");
    }
}
