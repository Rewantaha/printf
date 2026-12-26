CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic -std=gnu89

OBJ = _printf.o output.o parse.o format.o conversions.o

all: demo

$(OBJ): printf.h

demo: examples/main.c $(OBJ)
	$(CC) $(CFLAGS) examples/main.c $(OBJ) -o demo

test: 
	./tests/run_tests.sh

clean:
	rm -f $(OBJ) demo tests/test_printf

.PHONY: all test clean
