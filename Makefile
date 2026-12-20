.PHONY: all clean

all : laborat3

clean : 
	del /Q laborat3.exe *.o

laborat3 : main.o dequ.o sorts.o benchmark.o
	gcc -o laborat3 main.o dequ.o sorts.o benchmark.o

main.o : main.c dequ.h sorts.h benchmark.h
	gcc -c -o main.o main.c

dequ.o : dequ.c dequ.h
	gcc -c -o dequ.o dequ.c

sorts.o : sorts.c sorts.h
	gcc -c -o sorts.o sorts.c

benchmark.o : benchmark.c benchmark.h dequ.h sorts.h
	gcc -c -o benchmark.o benchmark.c