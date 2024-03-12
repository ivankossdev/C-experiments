main: main.o simvol_handler.o draw.o font.o
	gcc -o main main.o simvol_handler.o draw.o font.o
main.o: main.c
	gcc -c main.c
simvol_handler.o: simvol_handler.c
	gcc -c simvol_handler.c
draw.o: draw.c
	gcc -c draw.c
font.o: font.c
	gcc -c font.c
clean:
	rm -f *.o main