CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: make_zombie multi_wait multi_SIGCHILD waitid child_status sighandler_child_status

make_zombie: make_zombie.o
	$(CC) $(CFLAGS) -o $@ $^

child_status: child_status.o print_wait_status.o
	$(CC) $(CFLAGS) -o $@ $^

multi_wait: multi_wait.o
	$(CC) $(CFLAGS) -o $@ $^

multi_SIGCHILD: multi_SIGCHILD.o print_wait_status.o
	$(CC) $(CFLAGS) -o $@ $^

waitid: waitid.o
	$(CC) $(CFLAGS) -o $@ $^

sighandler_child_status: sighandler_child_status.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c files into .o files
make_zombie.o: make_zombie.c
	$(CC) $(CFLAGS) -c $<

child_status.o: child_status.c print_wait_status.o
	$(CC) $(CFLAGS) -c $<

print_wait_status.o: print_wait_status.c print_wait_status.h
	$(CC) $(CFLAGS) -c $<

multi_wait.o: multi_wait.c
	$(CC) $(CFLAGS) -c $<

multi_SIGCHILD.o: multi_SIGCHILD.c print_wait_status.h
	$(CC) $(CFLAGS) -c $<

waitid.o: waitid.c
	$(CC) $(CFLAGS) -c $<

sighandler_child_status.o: sighandler_child_status.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o make_zombie multi_wait multi_SIGCHILD waitid \
                  child_status  sighandler_child_status

