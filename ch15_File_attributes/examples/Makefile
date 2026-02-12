CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: t_chown  t_stat t_umask utimensat utimes


t_chown: t_chown.o ugid_functions.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

t_stat: t_stat.o error_functions.o file_perms.o
	$(CC) $(CFLAGS) -o $@ $^

t_umask: t_umask.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

utimensat: utimensat.o
	$(CC) $(CFLAGS) -o $@ $^

utimes: utimes.o
	$(CC) $(CFLAGS) -o $@ $^



error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

ugid_functions.o: ugid_functions.c ugid_functions.h
	$(CC) $(CFLAGS) -c $<

curr_time.o: curr_time.c curr_time.h 
	$(CC) $(CFLAGS) -c $<

t_chown.o: t_chown.c ugid_functions.h hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

t_stat.o: t_stat.c hdr.h file_perms.h error_functions.h 
	$(CC) $(CFLAGS) -c $<

t_umask.o: t_umask.c error_functions.h
	$(CC) $(CFLAGS) -c $<

utimensat.o: utimensat.c
	$(CC) $(CFLAGS) -c $<

utimes.o: utimes.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o t_chown t_stat t_umask utimensat utimes
