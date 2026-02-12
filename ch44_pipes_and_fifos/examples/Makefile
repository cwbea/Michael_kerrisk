CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: EPIPE fifo_seqnum_server fifo_seqnum_client pipe_ls_wc \
	popen_glob pipe pipe_sync simple_pipe

# Executables and their dependencies
EPIPE: EPIPE.o
	$(CC) $(CFLAGS) -o $@ $^

fifo_seqnum_server: fifo_seqnum_server.o
	$(CC) $(CFLAGS) -o $@ $^

fifo_seqnum_client: fifo_seqnum_client.o
	$(CC) $(CFLAGS) -o $@ $^

pipe_ls_wc: pipe_ls_wc.o
	$(CC) $(CFLAGS) -o $@ $^

popen_glob: popen_glob.o
	$(CC) $(CFLAGS) -o $@ $^

pipe: pipe.o
	$(CC) $(CFLAGS) -o $@ $^

pipe_sync: pipe_sync.o
	$(CC) $(CFLAGS) -o $@ $^

simple_pipe: simple_pipe.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
EPIPE.o: EPIPE.c
	$(CC) $(CFLAGS) -c $<

fifo_seqnum_server.o: fifo_seqnum_server.c
	$(CC) $(CFLAGS) -c $<

fifo_seqnum_client.o: fifo_seqnum_client.c
	$(CC) $(CFLAGS) -c $<

pipe_ls_wc.o: pipe_ls_wc.c
	$(CC) $(CFLAGS) -c $<

popen_glob.o: popen_glob.c
	$(CC) $(CFLAGS) -c $<

pipe.o: pipe.c
	$(CC) $(CFLAGS) -c $<

pipe_sync.o: pipe_sync.c
	$(CC) $(CFLAGS) -c $<

simple_pipe.o: simple_pipe.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o EPIPE fifo_seqnum_server fifo_seqnum_client \
		pipe_ls_wc popen_glob pipe pipe_sync simple_pipe

