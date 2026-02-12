CC = gcc
CFLAGS = -Wall -Wextra -g

EXECS = ex1_svmsg_create ex1_svmsg_receive ex1_svmsg_send ex2_svmsg_seqnum_client \
       ex2_svmsg_seqnum_server ex4_svmsg_file_client ex4_svmsg_file_server \
       ex5_svmsg_file_client ex5_svmsg_file_server ex6_sysv_client

.PHONY: all clean

all: $(EXECS)

ex1_svmsg_create: ex1_svmsg_create.c
	$(CC) $(CFLAGS) -o $@ $^

ex1_svmsg_receive: ex1_svmsg_receive.c
	$(CC) $(CFLAGS) -o $@ $^

ex1_svmsg_send: ex1_svmsg_send.c
	$(CC) $(CFLAGS) -o $@ $^

ex2_svmsg_seqnum_client: ex2_svmsg_seqnum_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex2_svmsg_seqnum_server: ex2_svmsg_seqnum_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex4_svmsg_file_client: ex4_svmsg_file_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex4_svmsg_file_server: ex4_svmsg_file_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex5_svmsg_file_client: ex5_svmsg_file_client.c
	$(CC) $(CFLAGS) -o $@ $^

ex5_svmsg_file_server: ex5_svmsg_file_server.c
	$(CC) $(CFLAGS) -o $@ $^

ex6_sysv_client: ex6_sysv_client.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(EXECS) *.o

