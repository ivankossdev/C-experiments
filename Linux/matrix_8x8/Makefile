main: main.o shape.o font.o display.o exp_func.o
	gcc -o main main.o shape.o font.o display.o exp_func.o
main.o: main.c
	gcc -c main.c
shape.o: shape.c
	gcc -c shape.c
font.o: font.c
	gcc -c font.c
display.o: display.c
	gcc -c display.c
exp_func.o: exp_func.c
	gcc -c exp_func.c
clear:
	rm -f *.o main