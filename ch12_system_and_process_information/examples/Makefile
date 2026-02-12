CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: procfs_pidmax t_uname

procfs_pidmax: procfs_pidmax.o error_functions.o 
	$(CC) $(CFLAGS) -o $@ $^

t_uname: t_uname.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

curr_time.o: curr_time.c curr_time.h 
	$(CC) $(CFLAGS) -c $<

procfs_pidmax.o: procfs_pidmax.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

t_uname.o: t_uname.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o procfs_pidmax t_uname
