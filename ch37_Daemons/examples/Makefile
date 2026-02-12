CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build both executables
all: daemon_SIGHUP test_become_daemon

# Link object files into executables
daemon_SIGHUP: daemon_SIGHUP.o become_daemon.o
	$(CC) $(CFLAGS) -o $@ $^

test_become_daemon: test_become_daemon.o become_daemon.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
daemon_SIGHUP.o: daemon_SIGHUP.c become_daemon.h
	$(CC) $(CFLAGS) -c $<

test_become_daemon.o: test_become_daemon.c become_daemon.h
	$(CC) $(CFLAGS) -c $<

become_daemon.o: become_daemon.c become_daemon.h
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o daemon_SIGHUP test_become_daemon

