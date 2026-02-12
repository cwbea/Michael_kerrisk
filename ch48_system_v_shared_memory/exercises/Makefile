CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

# Default target
all: ex1_svshm_xfr_reader ex1_svshm_xfr_writer ex3_svshm_xfr_writer \
	ex3_svshm_xfr_reader ex4_svshm_mon ex5_dir_service_main ex6_svshm_ls

# =========================
# Executables
# =========================

ex1_svshm_xfr_reader: ex1_svshm_xfr_reader.o ex1_event_flags.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_svshm_xfr_writer: ex1_svshm_xfr_writer.o ex1_event_flags.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_svshm_xfr_reader: ex3_svshm_xfr_reader.o binary_sems.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_svshm_xfr_writer: ex3_svshm_xfr_writer.o binary_sems.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_svshm_mon: ex4_svshm_mon.o 
	$(CC) $(CFLAGS) -o $@ $^

ex5_dir_service_main: ex5_dir_service_main.o ex5_dir_service.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_svshm_ls: ex6_svshm_ls.o 
	$(CC) $(CFLAGS) -o $@ $^

# =========================
# Object files 
# =========================

ex1_svshm_xfr_reader.o: ex1_svshm_xfr_reader.c ex1_event_flags.h
	$(CC) $(CFLAGS) -c $<

ex1_svshm_xfr_writer.o: ex1_svshm_xfr_writer.c ex1_event_flags.h
	$(CC) $(CFLAGS) -c $<

ex3_svshm_xfr_reader.o: ex3_svshm_xfr_reader.c binary_sems.h ex3_svshm_xfr.h
	$(CC) $(CFLAGS) -c $<

ex3_svshm_xfr_writer.o: ex3_svshm_xfr_writer.c binary_sems.h ex3_svshm_xfr.h
	$(CC) $(CFLAGS) -c $<

ex4_svshm_mon.o: ex4_svshm_mon.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex5_dir_service_main.o: ex5_dir_service_main.c ex5_dir_service.h    	
	$(CC) $(CFLAGS) -c $<

ex6_svshm_ls.o: ex6_svshm_ls.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex5_dir_service.o: ex5_dir_service.c ex5_dir_service.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_event_flags.o: ex1_event_flags.c ex1_event_flags.h
	$(CC) $(CFLAGS) -c $<

binary_sems.o: binary_sems.c binary_sems.h semun.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_svshm_xfr_reader ex1_svshm_xfr_writer \
	ex3_svshm_xfr_writer ex3_svshm_xfr_reader ex4_svshm_mon \
	ex5_dir_service_main ex6_svshm_ls

