CC = gcc
CFLAGS = -Wall -Wextra -g

# Executables
EXECS = parse_ipc_out svmsg_demo_server

.PHONY: all clean

all: $(EXECS)

# Build all executables
parse_ipc_out: parse_ipc_out.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_demo_server: svmsg_demo_server.c
	$(CC) $(CFLAGS) -o $@ $^

# Clean up object files and executables
clean:
	rm -f $(EXECS) *.o

