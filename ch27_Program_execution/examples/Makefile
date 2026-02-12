CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

# Default target
all: closeonexec envargs dir.txt necho t_execle \
      t_execve t_execl t_execlp t_system 
 
# Compile .c files into .o files
closeonexec.o: closeonexec.c
	$(CC) $(CFLAGS) -c $<

envargs.o: envargs.c
	$(CC) $(CFLAGS) -c $<

necho.o: necho.c
	$(CC) $(CFLAGS) -c $<

simple_system.o: simple_system.c
	$(CC) $(CFLAGS) -c $<

t_execle.o: t_execle.c
	$(CC) $(CFLAGS) -c $<

t_execve.o: t_execve.c
	$(CC) $(CFLAGS) -c $<

t_execl.o: t_execl.c
	$(CC) $(CFLAGS) -c $<

t_execlp.o: t_execlp.c
	$(CC) $(CFLAGS) -c $<

t_system.o: t_system.c print_wait_status.h
	$(CC) $(CFLAGS) -c $<

system.o: system.c
	$(CC) $(CFLAGS) -c $<

# Link object files into executables
closeonexec: closeonexec.o
	$(CC) $(CFLAGS) -o $@ $^

envargs: envargs.o
	$(CC) $(CFLAGS) -o $@ $^

necho: necho.o
	$(CC) $(CFLAGS) -o $@ $^

t_execle: t_execle.o
	$(CC) $(CFLAGS) -o $@ $^

t_execve: t_execve.o
	$(CC) $(CFLAGS) -o $@ $^

t_execl: t_execl.o
	$(CC) $(CFLAGS) -o $@ $^

t_execlp: t_execlp.o
	$(CC) $(CFLAGS) -o $@ $^

t_system: t_system.o print_wait_status.o
	$(CC) $(CFLAGS) -o $@ $^


print_wait_status: print_wait_status.c
	$(CC) $(CFLAGS) -o $@ $^

# Clean up generated files
clean:
	rm -f *.o closeonexec envargs necho t_execle t_execve \
	       	t_execl t_execlp t_system

