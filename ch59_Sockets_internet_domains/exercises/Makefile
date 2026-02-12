CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_is_seqnum_sv ex1_is_seqnum_cl ex2_is_seqnum_sv ex2_is_seqnum_cl \
	ex3_us_xfr_sv ex3_us_xfr_cl ex4_is_kv_proto_server ex4_is_kv_proto_client \
	ex5_is_dgram

#the binary depends on object files
ex1_is_seqnum_sv: ex1_is_seqnum_sv.o ex1_read_line.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_is_seqnum_cl: ex1_is_seqnum_cl.o ex1_read_line.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_is_seqnum_sv: ex2_is_seqnum_sv.o ex1_read_line.o ex2_inet_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_is_seqnum_cl: ex2_is_seqnum_cl.o ex1_read_line.o ex2_inet_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_us_xfr_sv: ex3_us_xfr_sv.o ex3_us_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_us_xfr_cl: ex3_us_xfr_cl.o ex3_us_sockets.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_is_kv_proto_server: ex4_is_kv_proto_server.o ex4_kv_ops.o ex4_kv_signal.o ex4_kv_utils.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_is_kv_proto_client: ex4_is_kv_proto_client.o ex4_kv_client_modes.o \
	                ex4_kv_client_utils.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_is_dgram: ex5_is_dgram.o
	$(CC) $(CFLAGS) -o $@ $^


#rules to build each object file from .c
ex1_is_seqnum_sv.o: ex1_is_seqnum_sv.c is_seqnum.h ex1_read_line.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_is_seqnum_cl.o: ex1_is_seqnum_cl.c is_seqnum.h ex1_read_line.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_read_line.o: ex1_read_line.c ex1_read_line.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex2_inet_sockets.o: ex2_inet_sockets.c ex2_inet_sockets.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex2_is_seqnum_sv.o: ex2_is_seqnum_sv.c is_seqnum.h ex1_read_line.h tlpi_hdr.h\
		    ex2_inet_sockets.h
	$(CC) $(CFLAGS) -c $<

ex2_is_seqnum_cl.o: ex2_is_seqnum_cl.c is_seqnum.h ex1_read_line.h tlpi_hdr.h \
	            ex2_inet_sockets.h
	$(CC) $(CFLAGS) -c $<

ex3_us_sockets.o: ex3_us_sockets.c ex3_us_sockets.h 
	$(CC) $(CFLAGS) -c $<

ex3_us_xfr_sv.o: ex3_us_xfr_sv.c ex3_us_xfr.h ex3_us_sockets.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex3_us_xfr_cl.o: ex3_us_xfr_cl.c ex3_us_xfr.h ex3_us_sockets.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex4_is_kv_proto_server.o: ex4_is_kv_proto_server.c ex4_kv_ops.h ex4_kv_proto.h \
	                  ex4_kv_signal.h ex4_kv_utils.h
	$(CC) $(CFLAGS) -c $<

ex4_kv_ops.o: ex4_kv_ops.c ex4_kv_ops.h ex4_kv_proto.h 
	$(CC) $(CFLAGS) -c $<

ex4_kv_signal.o: ex4_kv_signal.c ex4_kv_signal.h
	$(CC) $(CFLAGS) -c $<

ex4_kv_utils.o: ex4_kv_utils.c ex4_kv_utils.h
	$(CC) $(CFLAGS) -c $<

ex4_is_kv_proto_client.o: ex4_is_kv_proto_client.c ex4_kv_client.h 
	$(CC) $(CFLAGS) -c $<

ex4_kv_client_modes.o: ex4_kv_client_modes.c ex4_kv_client.h
	$(CC) $(CFLAGS) -c $<

ex4_kv_client_utils.o: ex4_kv_client_utils.c ex4_kv_client.h
	$(CC) $(CFLAGS) -c $<



clean:
	rm -f *.o ex1_is_seqnum_sv ex1_is_seqnum_cl ex2_is_seqnum_sv ex2_is_seqnum_cl \
		  ex3_us_xfr_sv ex3_us_xfr_cl ex4_is_kv_proto_server \
		  ex4_is_kv_proto_client ex5_is_dgram
