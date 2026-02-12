CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: ex1_my_isatty ex2_my_ttyname_r ex3_my_getpass ex4_check_terminal_mode


#binary
ex1_my_isatty: ex1_my_isatty.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_my_ttyname_r: ex2_my_ttyname_r.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_my_getpass: ex3_my_getpass.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_check_terminal_mode: ex4_check_terminal_mode.o
	$(CC) $(CFLAGS) -o $@ $^


#object
ex1_my_isatty.o: ex1_my_isatty.c
	$(CC) $(CFLAGS) -c $<

ex2_my_ttyname_r.o: ex2_my_ttyname_r.c
	$(CC) $(CFLAGS) -c $<

ex3_my_getpass.o: ex3_my_getpass.c
	$(CC) $(CFLAGS) -c $<

ex4_check_terminal_mode.o: ex4_check_terminal_mode.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o ex1_my_isatty ex2_my_ttyname_r ex3_my_getpass ex4_check_terminal_mode
