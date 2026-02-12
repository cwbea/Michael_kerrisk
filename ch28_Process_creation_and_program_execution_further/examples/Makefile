CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: accton acct_view t_clone t_execve t_fork

# Link object files into executables
accton: accton.o
	$(CC) $(CFLAGS) -o $@ $^

acct_view: acct_view.o
	$(CC) $(CFLAGS) -o $@ $^

t_clone: t_clone.o
	$(CC) $(CFLAGS) -o $@ $^

t_execve: t_execve.o
	$(CC) $(CFLAGS) -o $@ $^

t_fork: t_fork.o
	$(CC) $(CFLAGS) -o $@ $^


# Compile .c files into .o files
accton.o: accton.c
	$(CC) $(CFLAGS) -c $<

acct_view.o: acct_view.c
	$(CC) $(CFLAGS) -c $<

t_clone.o: t_clone.c
	$(CC) $(CFLAGS) -c $<

t_execve.o: t_execve.c
	$(CC) $(CFLAGS) -c $<

t_fork.o: t_fork.c
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o accton acct_view t_clone t_execve t_fork

