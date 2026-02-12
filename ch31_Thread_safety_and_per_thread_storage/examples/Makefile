CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: strerror_test strerror_test_tls test_strerror_tsd

# Link object files into executables
strerror_test: strerror_test.o
	$(CC) $(CFLAGS) -o $@ $^

strerror_test_tls: strerror_test_tls.o
	$(CC) $(CFLAGS) -o $@ $^

test_strerror_tsd: test_strerror_tsd.o strerror_tsd.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
strerror_test.o: strerror_test.c
	$(CC) $(CFLAGS) -c $<

strerror_test_tls.o: strerror_test_tls.c
	$(CC) $(CFLAGS) -c $<

test_strerror_tsd.o: test_strerror_tsd.c strerror_tsd.h
	$(CC) $(CFLAGS) -c $<

# Compile necessary .c files into object files
strerror_tsd.o: strerror_tsd.c
	$(CC) $(CFLAGS) -c $<

strerror_tls.o: strerror_tls.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o strerror_test strerror_test_tls test_strerror_tsd

