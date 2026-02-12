CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: calendar_time current_time gmt_time mktime process_time show_time \
       strtime


calendar_time: calendar_time.o error_functions.o curr_time.o
	$(CC) $(CFLAGS) -o $@ $^

current_time: current_time.o curr_time.o
	$(CC) $(CFLAGS) -o $@ $^

gmt_time: gmt_time.o
	$(CC) $(CFLAGS) -o $@ $^

mktime: mktime.o
	$(CC) $(CFLAGS) -o $@ $^

process_time: process_time.o error_functions.o get_num.o
	$(CC) $(CFLAGS) -o $@ $^

show_time: show_time.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

strtime: strtime.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^




error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

curr_time.o: curr_time.c curr_time.h 
	$(CC) $(CFLAGS) -c $<

calendar_time.o: calendar_time.c error_functions.h
	$(CC) $(CFLAGS) -c $<

current_time.o: current_time.c curr_time.h error_functions.h
	$(CC) $(CFLAGS) -c $<

gmt_time.o: gmt_time.c
	$(CC) $(CFLAGS) -c $<

mktime.o: mktime.c
	$(CC) $(CFLAGS) -c $<

process_time.o: process_time.c error_functions.h get_num.h
	$(CC) $(CFLAGS) -c $<

show_time.o: show_time.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

strtime.o: strtime.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o calendar_time current_time gmt_time mktime \
                 process_time show_time strtime
