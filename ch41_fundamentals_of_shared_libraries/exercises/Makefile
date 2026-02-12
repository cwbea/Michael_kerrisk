CC = gcc
CFLAGS = -Wall -Wextra -g

# Static library target
STATIC_LIB = libhello.a
# Shared library target
SHARED_LIB = libhello.so

.PHONY: all

# Default target: build both executables, static and shared libraries
all: hello_dynamic hello_static $(STATIC_LIB) $(SHARED_LIB)

# Create the static library "libhello.a"
$(STATIC_LIB): hello.o
	ar rcs $@ $^

# Create the shared library "libhello.so"
$(SHARED_LIB): hello.o
	$(CC) $(CFLAGS) -shared -o $@ $^

# Create the executable "hello_static" from hello.o and the static library
hello_static: hello.o $(STATIC_LIB)
	$(CC) $(CFLAGS) -o $@ $^

# Create the executable "hello_dynamic" from hello.o and the shared library
hello_dynamic: hello.o $(SHARED_LIB)
	$(CC) $(CFLAGS) -o $@ $^ -L.

# Compile the hello.c file into an object file (hello.o)
hello.o: hello.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o hello_static hello_dynamic $(STATIC_LIB) $(SHARED_LIB)

