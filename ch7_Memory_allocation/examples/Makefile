CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: free_and_sbrk

free_and_sbrk: free_and_sbrk.o error_functions.o get_num.o
	$(CC) $(CFLAGS) -o $@ $^




error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

free_and_sbrk.o: free_and_sbrk.c error_functions.h hdr.h get_num.h
	$(CC) $(CFLAGS) -c $<



clean:
	rm -f *.o free_and_sbrk 
