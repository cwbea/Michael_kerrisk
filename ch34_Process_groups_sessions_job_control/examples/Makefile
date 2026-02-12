CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target: build all executables
all: catch_SIGHUP orphaned_grp_SIGHUP t_setsid handling_SIGTSTP \
	disc_SIGHUP child_pgid job_mon

# Link object files into executables
catch_SIGHUP: catch_SIGHUP.o
	$(CC) $(CFLAGS) -o $@ $^

orphaned_grp_SIGHUP: orphaned_grp_SIGHUP.o
	$(CC) $(CFLAGS) -o $@ $^

t_setsid: t_setsid.o
	$(CC) $(CFLAGS) -o $@ $^

handling_SIGTSTP: handling_SIGTSTP.o
	$(CC) $(CFLAGS) -o $@ $^

disc_SIGHUP: disc_SIGHUP.o
	$(CC) $(CFLAGS) -o $@ $^

child_pgid: child_pgid.o
	$(CC) $(CFLAGS) -o $@ $^

job_mon: job_mon.o
	$(CC) $(CFLAGS) -o $@ $^



# Compile .c files into .o files
catch_SIGHUP.o: catch_SIGHUP.c
	$(CC) $(CFLAGS) -c $<

orphaned_grp_SIGHUP.o: orphaned_grp_SIGHUP.c
	$(CC) $(CFLAGS) -c $<

t_setsid.o: t_setsid.c
	$(CC) $(CFLAGS) -c $<

handling_SIGTSTP.o: handling_SIGTSTP.c
	$(CC) $(CFLAGS) -c $<

disc_SIGHUP.o: disc_SIGHUP.c
	$(CC) $(CFLAGS) -c $<

child_pgid.o: child_pgid.c
	$(CC) $(CFLAGS) -c $<

job_mon.o: job_mon.c
	$(CC) $(CFLAGS) -c $<

# Clean up generated files
clean:
	rm -f *.o catch_SIGHUP orphaned_grp_SIGHUP t_setsid \
		handling_SIGTSTP disc_SIGHUP child_pgid job_mon

