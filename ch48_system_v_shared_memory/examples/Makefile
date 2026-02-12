CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

# Default target
all: svshm_attach svshm_create svshm_rm svshm_info \
     svshm_xfr_reader svshm_xfr_writer

# =========================
# Executables
# =========================

svshm_attach: svshm_attach.o svshm.o
	$(CC) $(CFLAGS) -o $@ $^

svshm_create: svshm_create.o svshm.o
	$(CC) $(CFLAGS) -o $@ $^

svshm_rm: svshm_rm.o svshm.o
	$(CC) $(CFLAGS) -o $@ $^

svshm_info: svshm_info.o svshm.o
	$(CC) $(CFLAGS) -o $@ $^

svshm_xfr_reader: svshm_xfr_reader.o svshm_xfr.o
	$(CC) $(CFLAGS) -o $@ $^

svshm_xfr_writer: svshm_xfr_writer.o svshm_xfr.o
	$(CC) $(CFLAGS) -o $@ $^

# =========================
# Object files (SECOND)
# =========================

svshm_attach.o: svshm_attach.c svshm.h
	$(CC) $(CFLAGS) -c $<

svshm_create.o: svshm_create.c svshm.h svshmsemun.h
	$(CC) $(CFLAGS) -c $<

svshm_rm.o: svshm_rm.c svshm.h
	$(CC) $(CFLAGS) -c $<

svshm_info.o: svshm_info.c svshm.h
	$(CC) $(CFLAGS) -c $<

svshm.o: svshm.c svshm.h svshmsemun.h
	$(CC) $(CFLAGS) -c $<

svshm_xfr_reader.o: svshm_xfr_reader.c svshm_xfr.h
	$(CC) $(CFLAGS) -c $<

svshm_xfr_writer.o: svshm_xfr_writer.c svshm_xfr.h
	$(CC) $(CFLAGS) -c $<

svshm_xfr.o: svshm_xfr.c svshm_xfr.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o svshm_attach svshm_create svshm_rm \
	      svshm_info svshm_xfr_reader svshm_xfr_writer

