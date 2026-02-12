CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: demo_uid idshow shadow

demo_uid: demo_uid.o
	$(CC) $(CFLAGS) -o $@ $^

idshow: idshow.o ugid_functions.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

shadow: shadow.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

demo_uid.o: demo_uid.c
	$(CC) $(CFLAGS) -c $<

idshow.o: idshow.c ugid_functions.h error_functions.h
	$(CC) $(CFLAGS) -c $<

shadow.o: shadow.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o demo_uid idshow shadow

