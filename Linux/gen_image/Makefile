TARGET = app
CC = gcc
CFLAGS = -c -Wall

PREF_SRC = ./src/
PREF_OBJ = ./obj/

SRC = $(wildcard $(PREF_SRC)*.c)
OBJ = $(patsubst $(PREF_SRC)%.c, $(PREF_OBJ)%.o, $(SRC)) 

$(TARGET): $(OBJ)
	$(CC) -o $(TARGET) $(OBJ) 
$(PREF_OBJ)%.o: $(PREF_SRC)%.c
	$(CC) $(CFLAGS) $< -o $@ 
clean:
	rm -f $(PREF_OBJ)*.o $(TARGET) *.bmp