CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: new_intr no_echo test_tty_functions demo_SIGWINCH

#binary
new_intr: new_intr.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

no_echo: no_echo.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

test_tty_functions: test_tty_functions.o tty_functions.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

demo_SIGWINCH: demo_SIGWINCH.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^



#object
new_intr.o: new_intr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

no_echo.o: no_echo.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tty_functions.o: tty_functions.c tty_functions.h
	$(CC) $(CFLAGS) -c $<

test_tty_functions.o: test_tty_functions.c tty_functions.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

demo_SIGWINCH.o: demo_SIGWINCH.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o new_intr no_echo test_tty_functions demo_SIGWINCH
