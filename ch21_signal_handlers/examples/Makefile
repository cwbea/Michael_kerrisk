CC=gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lcrypt

.PHONY: all

all: abort nonreentrant sa_siginfo sigmask_longjmp t_sigaltstack

abort: abort.o
	$(CC) $(CFLAGS) -o $@ $^

nonreentrant: nonreentrant.o
	$(CC) $(CFLAGS)  -o $@ $^ $(LDFLAGS)

sa_siginfo: sa_siginfo.o
	$(CC) $(CFLAGS) -o $@ $^

sigmask_longjmp: sigmask_longjmp.o
	$(CC) $(CFLAGS) -o $@ $^

t_sigaltstack: t_sigaltstack.o
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f *.o abort nonreentrant sa_siginfo sigmask_longjmp t_sigaltstack

