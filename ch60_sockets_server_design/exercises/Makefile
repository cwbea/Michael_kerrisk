CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_is_echo_sv ex1_is_multi_echo_client ex2_is_echo_sv ex2_is_multi_echo_client

#binary
ex1_is_echo_sv: ex1_is_echo_sv.o tlpi_hdr.o become_daemon.o inet_sockets.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_is_multi_echo_client: ex1_is_multi_echo_client.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_is_echo_sv: ex2_is_echo_sv.o tlpi_hdr.o become_daemon.o inet_sockets.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_is_multi_echo_client: ex2_is_multi_echo_client.o
	$(CC) $(CFLAGS) -o $@ $^




#obj
tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

become_daemon.o: become_daemon.c become_daemon.h
	$(CC) $(CFLAGS) -c $<

inet_sockets.o: inet_sockets.c inet_sockets.h
	$(CC) $(CFLAGS) -c $<

ex1_is_echo_sv.o: ex1_is_echo_sv.c tlpi_hdr.h inet_sockets.h become_daemon.h
	$(CC) $(CFLAGS) -c $<

ex1_is_multi_echo_client.o: ex1_is_multi_echo_client.c
	$(CC) $(CFLAGS) -c $<

ex2_is_echo_sv.o: ex2_is_echo_sv.c tlpi_hdr.h become_daemon.h inet_sockets.h
	$(CC) $(CFLAGS) -c $<

ex2_is_multi_echo_client.o: ex2_is_multi_echo_client.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_is_echo_sv ex1_is_multi_echo_client ex2_is_echo_sv \
		ex2_is_multi_echo_client
