main: main.o shape.o font.o display.o
	gcc -o main main.o shape.o font.o display.o
main.o: main.c
	gcc -c main.c
shape.o: shape.c
	gcc -c shape.c
font.o: font.c
	gcc -c font.c
display.o: display.c
	gcc -c display.c
clear:
	rm -f *.o main