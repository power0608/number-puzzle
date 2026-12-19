# Makefile for Number Puzzle Game

CC = gcc
CFLAGS = -Wall -O2
TARGET = ../release/number_puzzle.exe

SOURCES = main.c game.c ui.c storage.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = game.h ui.h storage.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) $(OBJECTS)

rebuild: clean all

.PHONY: all clean rebuild