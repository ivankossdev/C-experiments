TARGET = app                       # Название приложения 
CC = gcc                           # Компелятор
PREF_SRC = ./src/
PREF_OBJ = ./obj/
SRC = $(wildcard $(PREF_SRC)*.c)                         # все файлы с расширение .с
OBJ = $(patsubst $(PREF_SRC)%.c, $(PREF_OBJ)%.o, $(SRC)) 
# возьмем  все названия .c -> patsubst %.c переименуем в .o %.o, возьмем все названия из $(SRC)

$(TARGET): $(OBJ)
	$(CC) -o $(TARGET) $(OBJ)
$(PREF_OBJ)%.o : $(PREF_SRC)%.c
	$(CC) -c $< -o $@ 
clean:
	rm -f $(TARGET) $(PREF_OBJ)*.o