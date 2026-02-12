CC = gcc
CFLAGS = -Wall -Wextra -g -fPIC
LDFLAGS = -shared
LIBS = -L. -ldemo -lmath -lx2

.PHONY: all

# Default target: build all executables and shared libraries
all: demo greetmain prog libdemo.so libmath.so

# Create the executable "demo" from demo.o
demo: demo.o libdemo.so
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Create the executable "greetmain" from greetmain.o and greet.o
greetmain: greetmain.o greet.o libdemo.so libmath.so
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Create the executable "prog" from main.o and other object files
prog: main.o mod1.o mod2.o mod3.o modx1.o modx2.o libdemo.so libmath.so
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Compile the shared library libdemo.so
libdemo.so: mod1.o mod3.o
	$(CC) $(LDFLAGS) -o $@ $^

# Compile the shared library libmath.so
libmath.so: mathlib.o mod2.o modx1.o modx2.o
	$(CC) $(LDFLAGS) -o $@ $^

# Compile the .c files into .o files
demo.o: demo.c
	$(CC) $(CFLAGS) -c $<

greet.o: greet.c
	$(CC) $(CFLAGS) -c $<

greetmain.o: greetmain.c
	$(CC) $(CFLAGS) -c $<

main.o: main.c
	$(CC) $(CFLAGS) -c $<

mod1.o: mod1.c
	$(CC) $(CFLAGS) -c $<

mod2.o: mod2.c
	$(CC) $(CFLAGS) -c $<

mod3.o: mod3.c
	$(CC) $(CFLAGS) -c $<

modx1.o: modx1.c
	$(CC) $(CFLAGS) -c $<

modx2.o: modx2.c
	$(CC) $(CFLAGS) -c $<

mathlib.o: mathlib.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o demo greetmain prog libdemo.so libmath.so

