CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: stat t_mount


stat: stat.o
	$(CC) $(CFLAGS) -o $@ $^

t_mount: t_mount.o error_functions.o 
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

stat.o: stat.c
	$(CC) $(CFLAGS) -c $<

t_mount.o: t_mount.c error_functions.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o stat t_mount
