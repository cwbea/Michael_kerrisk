CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: file_io_copy lseek open seek_io

file_io_copy: file_io_copy.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

lseek: lseek.o 
	$(CC) $(CFLAGS) -o $@ $^

open: open.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

seek_io: seek_io.o error_functions.o get_num.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h 
	$(CC) $(CFLAGS) -c $<

file_io_copy.o: file_io_copy.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

lseek.o: lseek.c hdr.h
	$(CC) $(CFLAGS) -c $<

open.o: open.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

seek_io.o: seek_io.c hdr.h error_functions.h get_num.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o file_io_copy lseek open seek_io
	
