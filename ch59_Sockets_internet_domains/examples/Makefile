CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: i6d_ucase_sv i6d_ucase_cl is_seqnum_sv is_seqnum_cl t_gethostbyname t_getservbyname

#the binary depends on object files
i6d_ucase_sv: i6d_ucase_sv.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

i6d_ucase_cl: i6d_ucase_cl.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

is_seqnum_sv: is_seqnum_sv.o tlpi_hdr.o read_line.o
	$(CC) $(CFLAGS) -o $@ $^

is_seqnum_cl: is_seqnum_cl.o tlpi_hdr.o read_line.o
	$(CC) $(CFLAGS) -o $@ $^

t_gethostbyname: t_gethostbyname.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

t_getservbyname: t_getservbyname.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^



#rules to build each object files from .c
i6d_ucase_sv.o: i6d_ucase_sv.c i6d_ucase.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

i6d_ucase_cl.o: i6d_ucase_cl.c i6d_ucase.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

is_seqnum_sv.o: is_seqnum_sv.c is_seqnum.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

is_seqnum_cl.o: is_seqnum_cl.c is_seqnum.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

t_gethostbyname.o: t_gethostbyname.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

t_getservbyname.o: t_getservbyname.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

read_line.o: read_line.c read_line.h
	$(CC) $(CFLAGS) -c $<

inet_sockets.o: inet_sockets.c inet_sockets.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o i6d_ucase_sv i6d_ucase_cl is_seqnum_sv is_seqnum_cl t_gethostbyname \
		  t_getservbyname


