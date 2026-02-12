CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: ex1 ex2


ex1: ex1.o get_num.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

ex2: ex2.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ex1.o: ex1.c get_num.h error_functions.h
	$(CC) $(CFLAGS) -c $<

ex2.o: ex2.c
	$(CC) $(CFLAGS) -c $<



clean:
	rm -f *.o ex1 ex2 
