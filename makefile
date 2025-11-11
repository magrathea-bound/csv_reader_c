CC = gcc
CFLAGS = -Wall -g
OBJ = main.o

all: main

main: main.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean: 
	rm -f *.o
 

