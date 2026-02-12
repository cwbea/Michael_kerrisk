CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_rlimit_memlock ex2_mapadv_dontneed

ex1_rlimit_memlock: ex1_rlimit_memlock.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_mapadv_dontneed: ex2_mapadv_dontneed.o
	$(CC) $(CFLAGS) -o $@ $^



ex1_rlimit_memlock.o: ex1_rlimit_memlock.c
	$(CC) $(CFLAGS) -c $<

ex2_mapadv_dontneed.o: ex2_mapadv_dontneed.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_rlimit_memlock ex2_mapadv_dontneed

