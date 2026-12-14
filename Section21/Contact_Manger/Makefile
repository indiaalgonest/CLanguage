CC     = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
OBJ    = main.o contact.o
TARGET = contact_manager

ifdef SANITIZE
CFLAGS += -fsanitize=address,undefined
endif

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

main.o: main.c contact.h
	$(CC) $(CFLAGS) -c main.c

contact.o: contact.c contact.h
	$(CC) $(CFLAGS) -c contact.c

test: $(TARGET)
	sh tests/run_tests.sh ./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) contacts.dat

.PHONY: test clean
