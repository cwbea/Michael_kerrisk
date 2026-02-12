CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: fpathconf t_sysconf


fpathconf: fpathconf.o error_functions.o 
	$(CC) $(CFLAGS) -o $@ $^

t_sysconf: t_sysconf.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

curr_time.o: curr_time.c curr_time.h 
	$(CC) $(CFLAGS) -c $<

fpathconf.o: fpathconf.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

t_sysconf.o: t_sysconf.c error_functions.h hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o fpathconf t_sysconf
