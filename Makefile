.PHONY: all clean

all : laborat3

clean : 
	del /Q laborat3.exe *.o

laborat3 : main.o dequ.o sortf.o sorts.o
	gcc -o laborat3 main.o dequ.o sortf.o sorts.o

main.o : main.c dequ.h sortf.h sorts.h
	gcc -c -o main.o main.c

dequ.o : dequ.c dequ.h
	gcc -c -o dequ.o dequ.c

sortf.o : sortf.c sortf.h
	gcc -c -o sortf.o sortf.c

sorts.o : sorts.c sorts.h
	gcc -c -o sorts.o sorts.c