CC = gcc
CFLAGS = -Wall -Wextra -Werror
TARGET = enseash
OBJ = main.o question1.o question2.o question3.o question4.o question5.o question6.o question7.o 

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

main.o: main.c question1.h question2.h question3.h question4.h
	$(CC) $(CFLAGS) -c main.c -o main.o

question1.o: question1.c question1.h
	$(CC) $(CFLAGS) -c question1.c -o question1.o

question2.o: question2.c question2.h  question5.h  question1.h question6.h question7.h 
	$(CC) $(CFLAGS) -c question2.c -o question2.o

question3.o: question3.c question1.h question3.h
	$(CC) $(CFLAGS) -c question3.c -o question3.o

question4.o: question4.c question1.h question4.h
	$(CC) $(CFLAGS) -c question4.c -o question4.o

question5.o:  question5.c  question5.h
	$(CC) $(CFLAGS) -c question5.c -o question5.o

question6.o:  question6.c  question6.h
	$(CC) $(CFLAGS) -c question6.c -o question6.o

question7.o : question7.c question7.h 
	$(CC) $(CFLAGS) -c question7.c -o question7.o

clean:
	rm -f $(OBJ) $(TARGET)
	
.PHONY: all clean
