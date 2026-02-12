CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: t_getopt

t_getopt: t_getopt.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^


t_getopt.o: t_getopt.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o t_getopt
