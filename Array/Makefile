main: main.o array_handler.o
	gcc -o test main.o array_handler.o
main.o: main.c
	gcc -c main.c
array_handler.o: array_handler.c
	gcc -c array_handler.c
clean:
	rm -f *.o test