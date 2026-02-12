CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: dump_utmpx utmpx_login view_lastlog

# Link object files into executables
dump_utmpx: dump_utmpx.o
	$(CC) $(CFLAGS) -o $@ $^

utmpx_login: utmpx_login.o
	$(CC) $(CFLAGS) -o $@ $^

view_lastlog: view_lastlog.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
dump_utmpx.o: dump_utmpx.c
	$(CC) $(CFLAGS) -c $<

utmpx_login.o: utmpx_login.c
	$(CC) $(CFLAGS) -c $<

view_lastlog.o: view_lastlog.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o dump_utmpx utmpx_login view_lastlog

