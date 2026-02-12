CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: mq_notify_sig pmsg_create pmsg_receive pmsg_unlink \
	mq_notify_thread pmsg_getattr pmsg_send

mq_notify_sig: mq_notify_sig.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pmsg_create: pmsg_create.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pmsg_receive: pmsg_receive.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pmsg_unlink: pmsg_unlink.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

mq_notify_thread: mq_notify_thread.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pmsg_getattr: pmsg_getattr.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

pmsg_send: pmsg_send.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^



mq_notify_sig.o: mq_notify_sig.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pmsg_create.o: pmsg_create.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pmsg_receive.o: pmsg_receive.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pmsg_unlink.o: pmsg_unlink.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

mq_notify_thread.o: mq_notify_thread.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pmsg_getattr.o: pmsg_getattr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

pmsg_send.o: pmsg_send.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o mq_notify_sig pmsg_create pmsg_receive pmsg_unlink \
		mq_notify_thread pmsg_getattr pmsg_send

