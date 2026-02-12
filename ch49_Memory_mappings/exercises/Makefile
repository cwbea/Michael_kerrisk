CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_cp ex2_mmapshm_xfr_reader ex2_mmapshm_xfr_writer ex3 \
       	ex3_sigsegv ex3_sigbus ex4_mapfixed_nonlinear

ex1_cp: ex1_cp.o 
	$(CC) $(CFLAGS) -o $@ $^

ex2_mmapshm_xfr_reader: ex2_mmapshm_xfr_reader.o tlpi_hdr.o 
	$(CC) $(CFLAGS) -o $@ $^

ex2_mmapshm_xfr_writer: ex2_mmapshm_xfr_writer.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex3: ex3.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_sigsegv: ex3_sigsegv.o 
	$(CC) $(CFLAGS) -o $@ $^

ex3_sigbus: ex3_sigbus.o 
	$(CC) $(CFLAGS) -o $@ $^

ex4_mapfixed_nonlinear: ex4_mapfixed_nonlinear.o 
	$(CC) $(CFLAGS) -o $@ $^


#object
ex1_cp.o: ex1_cp.c 
	$(CC) $(CFLAGS) -c $<

ex2_mmapshm_xfr_reader.o: ex2_mmapshm_xfr_reader.c tlpi_hdr.h ex2_shm_xfr.h
	$(CC) $(CFLAGS) -c $<

ex2_mmapshm_xfr_writer.o: ex2_mmapshm_xfr_writer.c tlpi_hdr.h ex2_shm_xfr.h
	$(CC) $(CFLAGS) -c $<

ex3.o: ex3.c
	$(CC) $(CFLAGS) -c $<

ex3_sigsegv.o: ex3_sigsegv.c 
	$(CC) $(CFLAGS) -c $<

ex3_sigbus.o: ex3_sigbus.c
	$(CC) $(CFLAGS) -c $<

ex4_mapfixed_nonlinear.o: ex4_mapfixed_nonlinear.c
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_cp ex2_mmapshm_xfr_reader ex2_mmapshm_xfr_writer \
		ex3 ex3_sigsegv ex3_sigbus ex4_mapfixed_nonlinear


