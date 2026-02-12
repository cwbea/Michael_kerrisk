CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: readv large_file mkstemp iov


readv: readv.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

large_file: large_file.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

mkstemp: mkstemp.o 
	$(CC) $(CFLAGS) -o $@ $^

iov: iov.o
	$(CC) $(CFLAGS) -o $@ $^


error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

readv.o: readv.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

large_file.o: large_file.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

mkstemp.o: mkstemp.c 
	$(CC) $(CFLAGS) -c $<

iov.o: iov.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o readv large_file mkstemp iov
