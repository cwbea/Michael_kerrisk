CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: intquit sigaction sig_sender t_kill ouch signal sig_receiver t_block t_killpg

intquit: intquit.o
	$(CC) $(CFLAGS) -o $@ $^

sigaction: sigaction.o
	$(CC) $(CFLAGS) -o $@ $^

sig_sender: sig_sender.o
	$(CC) $(CFLAGS) -o $@ $^

t_kill: t_kill.o
	$(CC) $(CFLAGS) -o $@ $^

ouch: ouch.o
	$(CC) $(CFLAGS) -o $@ $^

signal: signal.o
	$(CC) $(CFLAGS) -o $@ $^

sig_receiver: sig_receiver.o
	$(CC) $(CFLAGS) -o $@ $^

t_block: t_block.o
	$(CC) $(CFLAGS) -o $@ $^

t_killpg: t_killpg.o
	$(CC) $(CFLAGS) -o $@ $^


clean:
	rm -f *.o intquit sigaction sig_sender t_kill ouch signal sig_receiver \
		t_block  t_killpg

