CC = gcc
CFLAGS = -Wall -Wextra -g

# Executables
EXECS = ex1 ex2 ex3_fifo_seqnum_client ex3_fifo_seqnum_server ex4_fifo_seqnum_client \
        ex4_fifo_seqnum_server ex6_fifo_seqnum_client ex6_fifo_seqnum_server \
        ex7_fifo_client ex7_fifo_server

.PHONY: all clean

all: $(EXECS)

# Build all executables
ex1: ex1.c
	$(CC) $(CFLAGS) -o $@ $^

ex2: ex2.c
	$(CC) $(CFLAGS) -o $@ $^

ex3_fifo_seqnum_client: ex3_fifo_seqnum_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex3_fifo_seqnum_server: ex3_fifo_seqnum_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex4_fifo_seqnum_client: ex4_fifo_seqnum_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex4_fifo_seqnum_server: ex4_fifo_seqnum_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex6_fifo_seqnum_client: ex6_fifo_seqnum_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex6_fifo_seqnum_server: ex6_fifo_seqnum_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex7_fifo_client: ex7_fifo_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex7_fifo_server: ex7_fifo_server.c
	$(CC) $(CFLAGS) -o $@ $^

# Clean up object files and executables
clean:
	rm -f $(EXECS) *.o

