CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ud_ucase_cl ud_ucase_sv us_xfr_cl us_xfr_sv demo_bind_sock

ud_ucase_cl: ud_ucase_cl.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ud_ucase_sv: ud_ucase_sv.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

us_xfr_cl: us_xfr_cl.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

us_xfr_sv: us_xfr_sv.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

demo_bind_sock: demo_bind_sock.o 
	$(CC) $(CFLAGS) -o $@ $^



ud_ucase_cl.o: ud_ucase_cl.c ud_ucase.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ud_ucase_sv.o: ud_ucase_sv.c ud_ucase.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

us_xfr_cl.o: us_xfr_cl.c us_xfr.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

us_xfr_sv.o: us_xfr_sv.c us_xfr.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

demo_bind_sock.o: demo_bind_sock.c 
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<
clean:
	rm -f *.o ud_ucase_cl ud_ucase_sv us_xfr_cl us_xfr_sv demo_bind_sock

