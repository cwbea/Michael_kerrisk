CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

# Default target
all: mmcat t_mmap anon_mmap

# =========================
# Executables
# =========================

mmcat: mmcat.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

t_mmap: t_mmap.o tlpi_hdr.o 
	$(CC) $(CFLAGS) -o $@ $^

anon_mmap: anon_mmap.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

# =========================
# Object files
# =========================

mmcat.o: mmcat.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

t_mmap.o: t_mmap.c tlpi_hdr.h 
	$(CC) $(CFLAGS) -c $<

anon_mmap.o: anon_mmap.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o mmcat t_mmap anon_mmap

