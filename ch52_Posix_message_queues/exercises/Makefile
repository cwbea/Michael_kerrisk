CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex1_pmsg_create ex1_pmsg_getattr ex1_pmsg_send \
	ex1_pmsg_timedreceive ex1_pmsg_unlink  ex2_mq_seqnum_client\
	ex2_mq_seqnum_server ex3_mq_file_server ex3_mq_file_client \
	ex4_chat ex5_mq_notify_sig ex6_mq_notify_sigwaitinfo ex7_mq_notify_thread

ex1_pmsg_create: ex1_pmsg_create.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_pmsg_getattr: ex1_pmsg_getattr.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_pmsg_send: ex1_pmsg_send.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_pmsg_timedreceive: ex1_pmsg_timedreceive.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex1_pmsg_unlink: ex1_pmsg_unlink.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_mq_seqnum_client: ex2_mq_seqnum_client.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_mq_seqnum_server: ex2_mq_seqnum_server.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_mq_file_client: ex3_mq_file_client.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_mq_file_server: ex3_mq_file_server.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_chat: ex4_chat.o ex4_chat_utils.o 
	$(CC) $(CFLAGS) -o $@ $^

ex5_mq_notify_sig: ex5_mq_notify_sig.o 
	$(CC) $(CFLAGS) -o $@ $^

ex6_mq_notify_sigwaitinfo: ex6_mq_notify_sigwaitinfo.o 
	$(CC) $(CFLAGS) -o $@ $^

ex7_mq_notify_thread: ex7_mq_notify_thread.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^


ex1_pmsg_create.o: ex1_pmsg_create.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_pmsg_getattr.o: ex1_pmsg_getattr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_pmsg_send.o: ex1_pmsg_send.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_pmsg_timedreceive.o: ex1_pmsg_timedreceive.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex1_pmsg_unlink.o: ex1_pmsg_unlink.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex2_mq_seqnum_client.o: ex2_mq_seqnum_client.c tlpi_hdr.h ex2_mq_seqnum.h
	$(CC) $(CFLAGS) -c $<

ex2_mq_seqnum_server.o: ex2_mq_seqnum_server.c tlpi_hdr.h ex2_mq_seqnum.h
	$(CC) $(CFLAGS) -c $<

ex3_mq_file_client.o: ex3_mq_file_client.c tlpi_hdr.h ex3_mq_file.h 
	$(CC) $(CFLAGS) -c $<

ex3_mq_file_server.o: ex3_mq_file_server.c tlpi_hdr.h ex3_mq_file.h 
	$(CC) $(CFLAGS) -c $<

ex4_chat_utils.o: ex4_chat_utils.c ex4_chat_utils.h
	$(CC) $(CFLAGS) -c $<

ex4_chat.o: ex4_chat.c ex4_chat_utils.h ex4_chat_common.h
	$(CC) $(CFLAGS) -c $<

ex5_mq_notify_sig.o: ex5_mq_notify_sig.c 
	$(CC) $(CFLAGS) -c $<

ex6_mq_notify_sigwaitinfo.o: ex6_mq_notify_sigwaitinfo.c
	$(CC) $(CFLAGS) -c $<

ex7_mq_notify_thread.o: ex7_mq_notify_thread.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_pmsg_create ex1_pmsg_getattr ex1_pmsg_send \
		ex1_pmsg_timedreceive ex1_pmsg_unlink \
                 ex4_chat ex3_mq_file_client ex3_mq_file_server \
		ex2_mq_seqnum_client ex2_mq_seqnum_server \
	      ex5_mq_notify_sig ex6_mq_notify_sigwaitinfo ex7_mq_notify_thread

