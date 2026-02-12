CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_dgram ex2_us_xfr_cl ex2_us_xfr_sv ex3_seqnum_client ex3_seqnum_server ex4_dgram_test

ex1_dgram: ex1_dgram.c tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex1_dgram.c tlpi_hdr.c

ex2_us_xfr_cl: ex2_us_xfr_cl.c ex2_us_xfr.h tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex2_us_xfr_cl.c tlpi_hdr.c

ex2_us_xfr_sv: ex2_us_xfr_sv.c ex2_us_xfr.h tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex2_us_xfr_sv.c tlpi_hdr.c

ex3_seqnum_client: ex3_seqnum_client.c ex3_seqnum_socket.h tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex3_seqnum_client.c tlpi_hdr.c

ex3_seqnum_server: ex3_seqnum_server.c ex3_seqnum_socket.h tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex3_seqnum_server.c tlpi_hdr.c

ex4_dgram_test: ex4_dgram_test.c tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -o $@ ex4_dgram_test.c tlpi_hdr.c

clean:
	rm -f ex1_dgram ex2_us_xfr_cl ex2_us_xfr_sv ex3_seqnum_client ex3_seqnum_server ex4_dgram_test
