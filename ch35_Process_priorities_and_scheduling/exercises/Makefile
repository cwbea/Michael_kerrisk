CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: ex1 ex2 ex3 ex4 ex4b

# Link object files into executables
ex1: ex1.o
	$(CC) $(CFLAGS) -o $@ $^

ex2: ex2.o
	$(CC) $(CFLAGS) -o $@ $^

ex3: ex3.o
	$(CC) $(CFLAGS) -o $@ $^

ex4: ex4.o 
	$(CC) $(CFLAGS) -o $@ $^

ex4b: ex4b.o
	$(CC) $(CFLAGS) -o $@ $^



# Compile .c files into .o files
ex1.o: ex1.c
	$(CC) $(CFLAGS) -c $<

ex2.o: ex2.c
	$(CC) $(CFLAGS) -c $<

ex3.o: ex3.c
	$(CC) $(CFLAGS) -c $<

ex4.o: ex4.c
	$(CC) $(CFLAGS) -c $<

ex4b.o: ex4b.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o ex1 ex2 ex3 ex4 ex4b

