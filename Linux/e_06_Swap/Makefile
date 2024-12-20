main: main.o mem.o shape.o
	gcc -o main main.o mem.o shape.o
main.o: main.c
	gcc -c main.c
mem.o: mem.c
	gcc -c mem.c
shape.o: shape.c
	gcc -c shape.c
clear:
	rm -f *.o main