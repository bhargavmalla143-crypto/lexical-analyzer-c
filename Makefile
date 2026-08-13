lexical.out : main.o lexical.o
	gcc -o lexical.out main.o lexical.o

main.o : main.c lexical.h
	gcc -c main.c -o main.o

lexical.o : lexical.c lexical.h
	gcc -c lexical.c -o lexical.o

clear:
	rm *.o *.out
