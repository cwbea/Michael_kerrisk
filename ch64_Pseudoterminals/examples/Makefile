CC = gcc
CFLAG = -Wall -Wextra -g

.PHONY: all

all: script

#binary
script: script.o pty_fork.o tlpi_hdr.o tty_functions.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^


#object 
pty_master_open.o: pty_master_open.c pty_master_open.h tlpi_hdr.h 
	$(CC) $(CFLAGS) -c $<

pty_fork.o: pty_fork.c pty_fork.h pty_master_open.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tty_functions.o: tty_functions.c tty_functions.h 
	$(CC) $(CFLAGS) -c $<

script.o: script.c tlpi_hdr.h pty_fork.h tty_functions.h
	$(CC) $(CFLAGS) -c $<

pty_master_open_bsd.o: pty_master_open_bsd.c pty_master_open.h tlpi_hdr.h 


clean:
	rm -f *.o script

