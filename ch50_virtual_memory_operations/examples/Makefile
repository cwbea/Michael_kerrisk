CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: memlock t_mprotect

memlock: memlock.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

t_mprotect: t_mprotect.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

memlock.o: memlock.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

t_mprotect.o: t_mprotect.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o memlock t_mprotect

