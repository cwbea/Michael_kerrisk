CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: ex2 ex3 ex4 my_getlogin

# Link object files into executables
ex2: ex2.o
	$(CC) $(CFLAGS) -o $@ $^

ex3: ex3.o
	$(CC) $(CFLAGS) -o $@ $^

ex4: ex4.o
	$(CC) $(CFLAGS) -o $@ $^

my_getlogin: my_getlogin.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
ex2.o: ex2.c
	$(CC) $(CFLAGS) -c $<

ex3.o: ex3.c
	$(CC) $(CFLAGS) -c $<

ex4.o: ex4.c
	$(CC) $(CFLAGS) -c $<

my_getlogin.o: my_getlogin.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o ex2 ex3 ex4 my_getlogin

