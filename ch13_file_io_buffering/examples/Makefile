CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: direct_read od_or_sync setvbuf sync

direct_read: direct_read.o error_functions.o get_num.o
	$(CC) $(CFLAGS) -o $@ $^

od_or_sync: od_or_sync.o
	$(CC) $(CFLAGS) -o $@ $^

setvbuf: setvbuf.o
	$(CC) $(CFLAGS) -o $@ $^

sync: sync.o
	$(CC) $(CFLAGS) -o $@ $^




error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

curr_time.o: curr_time.c curr_time.h 
	$(CC) $(CFLAGS) -c $<

direct_read.o: direct_read.c hdr.h error_functions.h get_num.h
	$(CC) $(CFLAGS) -c $<

od_or_sync.o: od_or_sync.c
	$(CC) $(CFLAGS) -c $<

setvbuf.o: setvbuf.c 
	$(CC) $(CFLAGS) -c $<

sync.o: sync.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o direct_read od_or_sync setvbuf sync
