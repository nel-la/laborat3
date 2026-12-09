#include <stdio.h>

int main(){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    vvod();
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
