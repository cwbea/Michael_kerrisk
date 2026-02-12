CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: ex2_script_modified ex3_script_modified ex4_script ex4_script_replay \
	ex5_rlogin_server ex5_rlogin_client ex6_rlogin_server \
	ex6_rlogin_client ex7_unbuffer ex8_vi_script

ex2_script_modified: ex2_script_modified.o pty_fork.o tty_functions.o \
			tlpi_hdr.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_script_modified: ex3_script_modified.o pty_fork.o tty_functions.o \
			tlpi_hdr.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_script: ex4_script.o pty_fork.o tty_functions.o tlpi_hdr.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_script_replay: ex4_script_replay.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_rlogin_server: ex5_rlogin_server.o pty_fork.o tlpi_hdr.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_rlogin_client: ex5_rlogin_client.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_rlogin_server: ex6_rlogin_server.o pty_fork.o tlpi_hdr.o pty_master_open.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_rlogin_client: ex6_rlogin_client.o
	$(CC) $(CFLAGS) -o $@ $^

ex7_unbuffer: ex7_unbuffer.o tlpi_hdr.o pty_fork.o pty_master_open.o tty_functions.o
	$(CC) $(CFLAGS) -o $@ $^

ex8_vi_script: ex8_vi_script.o tlpi_hdr.o pty_fork.o pty_master_open.o tty_functions.o
	$(CC) $(CFLAGS) -o $@ $^





ex2_script_modified.o: ex2_script_modified.c pty_fork.h tty_functions.h \
			tlpi_hdr.h pty_master_open.h
	$(CC) $(CFLAGS) -c $<

ex3_script_modified.o: ex3_script_modified.c pty_fork.h tty_functions.h \
			tlpi_hdr.h pty_master_open.h
	$(CC) $(CFLAGS) -c $<

ex4_script.o: ex4_script.c pty_fork.h tty_functions.h tlpi_hdr.h pty_master_open.h
	$(CC) $(CFLAGS) -c $<

ex4_script_replay.o: ex4_script_replay.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex5_rlogin_server.o: ex5_rlogin_server.c tlpi_hdr.h pty_fork.h pty_master_open.h
	$(CC) $(CFLAGS) -c $<

ex5_rlogin_client.o: ex5_rlogin_client.c
	$(CC) $(CFLAGS) -c $<

ex6_rlogin_server.o: ex6_rlogin_server.c tlpi_hdr.h pty_fork.h pty_master_open.h
	$(CC) $(CFLAGS) -c $<

ex6_rlogin_client.o: ex6_rlogin_client.c
	$(CC) $(CFLAGS) -c $<

ex7_unbuffer.o: ex7_unbuffer.c tlpi_hdr.h pty_fork.h pty_master_open.h tty_functions.h
	$(CC) $(CFLAGS) -c $<

ex8_vi_script.o: ex8_vi_script.c tlpi_hdr.h pty_fork.h pty_master_open.h tty_functions.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pty_fork.o: pty_fork.c pty_fork.h pty_master_open.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pty_master_open.o: pty_master_open.c pty_master_open.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tty_functions.o: tty_functions.c tty_functions.h 
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex2_script_modified ex3_script_modified ex4_script_replay ex4_script \
		ex5_rlogin_server ex5_rlogin_client ex6_rlogin_server \
		ex6_rlogin_client ex7_unbuffer ex8_vi_script
