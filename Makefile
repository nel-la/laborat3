.PHONY: all clean install uninstall

all : laborat3

clean : 
	rm -rf laborat3 *.o

laborat3 : main.o dequ.o sortf.o sorts.o
	gcc -o laborat3 main.o dequ.o sortf.o sorts.o

main.o : main.c
	gcc -c -o main.o main.c

dequ.o : dequ.c
	gcc -c -o dequ.o dequ.c

sortf.o : sortf.c
	gcc -c -o sortf.o sortf.c

sorts.o : sorts.c
	gcc -c -o sorts.o sorts.c