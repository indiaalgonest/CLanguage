CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -g -Iinclude
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:src/%.c=build/%.o)
DEP     = $(OBJ:.o=.d)
TARGET  = student_records

ifdef SANITIZE
CFLAGS += -fsanitize=address,undefined
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

test: $(TARGET)
	sh tests/run_tests.sh ./$(TARGET)

clean:
	rm -rf build $(TARGET) students.dat

-include $(DEP)

.PHONY: all test clean
