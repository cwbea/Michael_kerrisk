CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: t_select select_robust poll_pipes demo_sigio epoll_input pselect \
	self_pipe

#binary
t_select: t_select.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

select_robust: select_robust.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

poll_pipes: poll_pipes.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

demo_sigio: demo_sigio.o tlpi_hdr.o tty_functions.o
	$(CC) $(CFLAGS) -o $@ $^

epoll_input: epoll_input.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pselect: pselect.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

self_pipe: self_pipe.c tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^
	

 


#object
t_select.o: t_select.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

select_robust.o: select_robust.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

poll_pipes.o: poll_pipes.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

demo_sigio.o: demo_sigio.c tlpi_hdr.h tty_functions.h
	$(CC) $(CFLAGS) -c $<

tty_functions.o: tty_functions.c tty_functions.c
	$(CC) $(CFLAGS) -c $<

epoll_input.o: epoll_input.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pselect.o: pselect.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

self_pipe.o: self_pipe.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o t_select select_robust poll_pipes demo_sigio epoll_input pselect \
		self_pipe
