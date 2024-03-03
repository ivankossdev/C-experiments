main: main.o rect.o
	gcc -o main main.o rect.o
main.o: main.c
	gcc -c main.c
rect.o: rect.c
	gcc -c rect.c
clean:
	rm -f *.o main