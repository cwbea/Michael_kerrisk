CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: is_echo_sv is_echo_cl socknames scm_rights_send scm_rights_recv scm_cred_recv \
	scm_cred_send

#binary
is_echo_sv: is_echo_sv.o tlpi_hdr.o inet_sockets.o become_daemon.o
	$(CC) $(CFLAGS) -o $@ $^

is_echo_cl: is_echo_cl.o tlpi_hdr.o inet_sockets.o
	$(CC) $(CFLAGS) -o $@ $^

socknames: socknames.o tlpi_hdr.o inet_sockets.o
	$(CC) $(CFLAGS) -o $@ $^

scm_rights_send: scm_rights_send.o unix_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

scm_rights_recv: scm_rights_recv.o unix_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

scm_cred_recv: scm_cred_recv.o unix_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

scm_cred_send: scm_cred_send.o unix_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^


#object
is_echo_sv.o: is_echo_sv.c tlpi_hdr.h become_daemon.h inet_sockets.h
	$(CC) $(CFLAGS) -c $<

is_echo_cl.o: is_echo_cl.c tlpi_hdr.h inet_sockets.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

inet_sockets.o: inet_sockets.c inet_sockets.h
	$(CC) $(CFLAGS) -c $<

become_daemon.o: become_daemon.c become_daemon.h tlpi_hdr.h 
	$(CC) $(CFLAGS) -c $<

socknames.o: socknames.c tlpi_hdr.h inet_sockets.h
	$(CC) $(CFLAGS) -c $<

scm_rights_send.o: scm_rights_send.c scm_rights.h tlpi_hdr.h unix_sockets.h
	$(CC) $(CFLAGS) -c $<

unix_sockets.o: unix_sockets.c unix_sockets.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

scm_rights_recv.o: scm_rights_recv.c scm_rights.h tlpi_hdr.h unix_sockets.h
	$(CC) $(CFLAGS) -c $<

scm_cred_recv.o: scm_cred_recv.c scm_cred.h tlpi_hdr.h unix_sockets.h
	$(CC) $(CFLAGS) -c $<

scm_cred_send.o: scm_cred_send.c scm_cred.h tlpi_hdr.h unix_sockets.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o is_echo_sv is_echo_cl socknames scm_rights_send scm_rights_recv \
		scm_cred_recv scm_cred_send
