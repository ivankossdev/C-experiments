main: main.o shape.o font.o
	gcc -o main main.o shape.o font.o
main.o: main.c
	gcc -c main.c
shape.o: shape.c
	gcc -c shape.c
font.o: font.c
	gcc -c font.c
clear:
	rm -f *.o main