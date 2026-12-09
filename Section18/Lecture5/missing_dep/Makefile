CC = gcc
CFLAGS = -Wall -g

program: main.o student.o
	$(CC) main.o student.o -o program

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

student.o: student.c
	$(CC) $(CFLAGS) -c student.c
