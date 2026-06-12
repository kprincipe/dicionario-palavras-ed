CC=gcc
FLAGS=-Wall -Wextra -ggdb

.PHONY: clean all

all: dicionario

dicionario: main.c
	$(CC) -o dicionario main.c $(FLAGS)

clean:
	rm dicionario
