CC = gcc
CFLAGS = -Wall  -Wextra
TARGET = enseash
OBJ = main.o question1.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

main.o: main.c question1.h
	$(CC) $(CFLAGS) -c main.c -o main.o

question1.o: question1.c question1.h
	$(CC) $(CFLAGS) -c question1.c -o question1.o

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
