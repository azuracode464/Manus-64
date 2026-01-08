# Makefile para o compilador Manus-64
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = cc
SOURCES = main.c compiler.c lexer.c parser.c codegen.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)

test: $(TARGET)
	./$(TARGET) tests/hello.c hello.bin

.PHONY: all clean test
