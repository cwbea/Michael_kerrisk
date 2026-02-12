CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: ex1 ex2 thread_incr

# Link object files into executables
ex1: ex1.o
	$(CC) $(CFLAGS) -o $@ $^

ex2: ex2.o thread_safe_btree.o
	$(CC) $(CFLAGS) -o $@ $^

thread_incr: thread_incr.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
ex1.o: ex1.c
	$(CC) $(CFLAGS) -c $<

ex2.o: ex2.c thread_safe_btree.h
	$(CC) $(CFLAGS) -c $<

thread_incr.o: thread_incr.c
	$(CC) $(CFLAGS) -c $<


# Compile thread_safe_btree.c into object file
thread_safe_btree.o: thread_safe_btree.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o ex1 ex2 thread_incr

