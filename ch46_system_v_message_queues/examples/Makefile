CC = gcc
CFLAGS = -Wall -Wextra -g

# Executables
EXECS = svmsg_chqbytes svmsg_file_client svmsg_file_server svmsg_ls svmsg_rm \
       svmsg_create svmsg_info svmsg_receive svmsg_send

.PHONY: all clean

# Default target: build all executables
all: $(EXECS)

# Build each executable
svmsg_chqbytes: svmsg_chqbytes.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_file_client: svmsg_file_client.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_file_server: svmsg_file_server.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_ls: svmsg_ls.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_rm: svmsg_rm.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_create: svmsg_create.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_info: svmsg_info.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_receive: svmsg_receive.c
	$(CC) $(CFLAGS) -o $@ $^

svmsg_send: svmsg_send.c
	$(CC) $(CFLAGS) -o $@ $^

# Clean up generated files
clean:
	rm -f $(EXECS) *.o

