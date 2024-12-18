main: main.o mem.o
	gcc -o main main.o mem.o
main.o: main.c
	gcc -c main.c
mem.o: mem.c
	gcc -c mem.c
clear:
	rm -f *.o main