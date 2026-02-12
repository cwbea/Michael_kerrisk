CC=gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lcrypt

.PHONY: all

all: check_passwd



check_passwd: check_passwd.o ugid_functions.o error_functions.o get_num.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

check_passwd.o: check_passwd.c ugid_functions.h error_functions.h get_num.o
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o check_passwd
