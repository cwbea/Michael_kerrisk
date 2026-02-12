CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: async_safe_receiver realtimesig sigfpe signalfd_sigval t_sigsuspend \
     catch_rtsigs receiver signal t_sigqueue t_sigwaitinfo

async_safe_receiver: async_safe_receiver.o
	$(CC) $(CFLAGS) -o $@ $^

realtimesig: realtimesig.o
	$(CC) $(CFLAGS) -o $@ $^

sigfpe: sigfpe.o
	$(CC) $(CFLAGS) -o $@ $^

signalfd_sigval: signalfd_sigval.o
	$(CC) $(CFLAGS) -o $@ $^

t_sigsuspend: t_sigsuspend.o
	$(CC) $(CFLAGS) -o $@ $^

catch_rtsigs: catch_rtsigs.o
	$(CC) $(CFLAGS) -o $@ $^

receiver: receiver.o
	$(CC) $(CFLAGS) -o $@ $^

signal: signal.o
	$(CC) $(CFLAGS) -o $@ $^

t_sigqueue: t_sigqueue.o
	$(CC) $(CFLAGS) -o $@ $^

t_sigwaitinfo: t_sigwaitinfo.o
	$(CC) $(CFLAGS) -o $@ $^

async_safe_receiver.o: async_safe_receiver.c
	$(CC) $(CFLAGS) -c $<

realtimesig.o: realtimesig.c
	$(CC) $(CFLAGS) -c $<

sigfpe.o: sigfpe.c
	$(CC) $(CFLAGS) -c $<

signalfd_sigval.o: signalfd_sigval.c
	$(CC) $(CFLAGS) -c $<

t_sigsuspend.o: t_sigsuspend.c
	$(CC) $(CFLAGS) -c $<

catch_rtsigs.o: catch_rtsigs.c
	$(CC) $(CFLAGS) -c $<

receiver.o: receiver.c
	$(CC) $(CFLAGS) -c $<

signal.o: signal.c
	$(CC) $(CFLAGS) -c $<

t_sigqueue.o: t_sigqueue.c
	$(CC) $(CFLAGS) -c $<

t_sigwaitinfo.o: t_sigwaitinfo.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o async_safe_receiver realtimesig sigfpe signalfd_sigval t_sigsuspend \
        catch_rtsigs receiver signal t_sigqueue t_sigwaitinfo

