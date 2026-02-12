CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all:  display_env getenv longjmp mem_segments modify_env setjmp_vars necho


display_env: display_env.o 
	$(CC) $(CFLAGS) -o $@ $^

getenv: getenv.o
	$(CC) $(CFLAGS) -o $@ $^

longjmp: longjmp.o
	$(CC) $(CFLAGS) -o $@ $^

mem_segments: mem_segments.o
	$(CC) $(CFLAGS) -o $@ $^

modify_env: modify_env.o error_functions.o
	$(CC) $(CFLAGS) -o $@ $^

setjmp_vars: setjmp_vars.o
	$(CC) $(CFLAGS) -o $@ $^

necho: necho.o
	$(CC) $(CFLAGS) -o $@ $^




error_functions.o: error_functions.c  hdr.h
	$(CC) $(CFLAGS) -c $<

get_num.o: get_num.c get_num.h
	$(CC) $(CFLAGS) -c $<

display_env.o: display_env.c hdr.h
	$(CC) $(CFLAGS) -c $<

getenv.o: getenv.c
	$(CC) $(CFLAGS) -c $<

longjmp.o: longjmp.c hdr.h
	$(CC) $(CFLAGS) -c $<

mem_segments.o: mem_segments.c
	$(CC) $(CFLAGS) -c $<

modify_env.o: modify_env.c hdr.h error_functions.h
	$(CC) $(CFLAGS) -c $<

setjmp_vars.o: setjmp_vars.c 
	$(CC) $(CFLAGS) -c $<

necho.o: necho.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o display_env getenv longjmp mem_segments modify_env \
                  setjmp_vars necho

