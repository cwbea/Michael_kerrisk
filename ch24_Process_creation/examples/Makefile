CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: footprint fork_file_sharing fork_sig_sync fork_whos_on_first t_fork t_vfork

footprint: footprint.o
	$(CC) $(CFLAGS) -o $@ $^

fork_file_sharing: fork_file_sharing.o
	$(CC) $(CFLAGS) -o $@ $^

fork_sig_sync: fork_sig_sync.o
	$(CC) $(CFLAGS) -o $@ $^

fork_whos_on_first: fork_whos_on_first.o
	$(CC) $(CFLAGS) -o $@ $^

t_fork: t_fork.o
	$(CC) $(CFLAGS) -o $@ $^

t_vfork: t_vfork.o
	$(CC) $(CFLAGS) -o $@ $^

footprint.o: footprint.c
	$(CC) $(CFLAGS) -c $<

fork_file_sharing.o: fork_file_sharing.c
	$(CC) $(CFLAGS) -c $<

fork_sig_sync.o: fork_sig_sync.c
	$(CC) $(CFLAGS) -c $<

fork_whos_on_first.o: fork_whos_on_first.c
	$(CC) $(CFLAGS) -c $<

t_fork.o: t_fork.c
	$(CC) $(CFLAGS) -c $<

t_vfork.o: t_vfork.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o footprint fork_file_sharing fork_sig_sync fork_whos_on_first\
	       	t_fork t_vfork

