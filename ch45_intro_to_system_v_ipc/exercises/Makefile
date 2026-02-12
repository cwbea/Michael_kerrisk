CC = gcc
CFLAGS = -Wall -Wextra -g

# Executables
EXECS = ex1_ftok ex2_myftok ex3_ipc_get_call_algo msg_que

.PHONY: all clean

all: $(EXECS)

# Build all executables
ex1_ftok: ex1_ftok.c
	$(CC) $(CFLAGS) -o $@ $^

ex2_myftok: ex2_myftok.c
	$(CC) $(CFLAGS) -o $@ $^

ex3_ipc_get_call_algo: ex3_ipc_get_call_algo.c
	$(CC) $(CFLAGS) -o $@ $^

msg_que: msg_que.c
	$(CC) $(CFLAGS) -o $@ $^

# Clean up object files and executables
clean:
	rm -f $(EXECS) *.o

