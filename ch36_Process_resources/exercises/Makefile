CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: ex1 ex2 ex3a ex3b ex3c

# Link object files into executables
ex1: ex1.o
	$(CC) $(CFLAGS) -o $@ $^

ex2: ex2.o
	$(CC) $(CFLAGS) -o $@ $^

ex3a: ex3a.o
	$(CC) $(CFLAGS) -o $@ $^

ex3b: ex3b.o
	$(CC) $(CFLAGS) -o $@ $^

ex3c: ex3c.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
ex1.o: ex1.c
	$(CC) $(CFLAGS) -c $<

ex2.o: ex2.c
	$(CC) $(CFLAGS) -c $<

ex3a.o: ex3a.c
	$(CC) $(CFLAGS) -c $<

ex3b.o: ex3b.c
	$(CC) $(CFLAGS) -c $<

ex3c.o: ex3c.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o ex1 ex2 ex3a ex3b ex3c

