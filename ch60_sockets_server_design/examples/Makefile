CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: id_echo_sv id_echo_cl is_echo_sv is_echo_inetd_sv

#the binary depends on object files
id_echo_sv: id_echo_sv.o inet_sockets.o become_daemon.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

id_echo_cl: id_echo_cl.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

is_echo_sv: is_echo_sv.o inet_sockets.o become_daemon.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

is_echo_inetd_sv: is_echo_inetd_sv.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^




#rules to build each object file from .c
inet_sockets.o: inet_sockets.c inet_sockets.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

become_daemon.o: become_daemon.c become_daemon.h
	$(CC) $(CFLAGS) -c $<

id_echo_sv.o: id_echo_sv.c inet_sockets.h tlpi_hdr.h id_echo.h become_daemon.h
	$(CC) $(CFLAGS) -c $<

id_echo_cl.o: id_echo_cl.c  tlpi_hdr.h id_echo.h
	$(CC) $(CFLAGS) -c $<

is_echo_sv.o: is_echo_sv.c inet_sockets.h tlpi_hdr.h become_daemon.h
	$(CC) $(CFLAGS) -c $<

is_echo_inetd_sv.o: is_echo_inetd_sv.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<






clean:
	rm -f *.o id_echo_sv id_echo_cl is_echo_sv is_echo_inetd_sv
