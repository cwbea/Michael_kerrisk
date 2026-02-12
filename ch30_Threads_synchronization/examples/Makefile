CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: cond_var set_mutex_type thread_incr_mutex thread_multijoin

# Link object files into executables
cond_var: cond_var.o
	$(CC) $(CFLAGS) -o $@ $^

set_mutex_type: set_mutex_type.o
	$(CC) $(CFLAGS) -o $@ $^

thread_incr_mutex: thread_incr_mutex.o
	$(CC) $(CFLAGS) -o $@ $^

thread_multijoin: thread_multijoin.o
	$(CC) $(CFLAGS) -o $@ $^


# Compile .c files into .o files
cond_var.o: cond_var.c
	$(CC) $(CFLAGS) -c $<

set_mutex_type.o: set_mutex_type.c
	$(CC) $(CFLAGS) -c $<

thread_incr_mutex.o: thread_incr_mutex.c
	$(CC) $(CFLAGS) -c $<

thread_multijoin.o: thread_multijoin.c
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o cond_var set_mutex_type thread_incr_mutex thread_multijoin

