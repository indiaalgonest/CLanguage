# Makefile for Student Project

CC = gcc
CFLAGS = -Wall -g

program: main.o student.o
	$(CC) main.o student.o -o program

main.o: main.c student.h
	$(CC) $(CFLAGS) -c main.c

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c

clean:
	rm -f *.o program
