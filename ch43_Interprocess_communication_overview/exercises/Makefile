CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: pipe_bandwidth posix_msg_q sys_v_msg_q unix_dom_datagram_sckt \
	unix_dom_stream_sckt

# Executables and their dependencies
pipe_bandwidth: pipe_bandwidth.o
	$(CC) $(CFLAGS) -o $@ $^

posix_msg_q: posix_msg_q.o
	$(CC) $(CFLAGS) -o $@ $^

sys_v_msg_q: sys_v_msg_q.o
	$(CC) $(CFLAGS) -o $@ $^

unix_dom_datagram_sckt: unix_dom_datagram_sckt.o
	$(CC) $(CFLAGS) -o $@ $^

unix_dom_stream_sckt: unix_dom_stream_sckt.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
pipe_bandwidth.o: pipe_bandwidth.c
	$(CC) $(CFLAGS) -c $<

posix_msg_q.o: posix_msg_q.c
	$(CC) $(CFLAGS) -c $<

sys_v_msg_q.o: sys_v_msg_q.c
	$(CC) $(CFLAGS) -c $<

unix_dom_datagram_sckt.o: unix_dom_datagram_sckt.c
	$(CC) $(CFLAGS) -c $<

unix_dom_stream_sckt.o: unix_dom_stream_sckt.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o pipe_bandwidth posix_msg_q sys_v_msg_q \
		unix_dom_datagram_sckt unix_dom_stream_sckt

