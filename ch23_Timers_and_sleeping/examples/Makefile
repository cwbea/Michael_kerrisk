CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: clock_nanosleep debug debug2 demo_timerfd  \
     timed_read t_nanosleep ptmr_sigev_thread 


clock_nanosleep: clock_nanosleep.o
	$(CC) $(CFLAGS) -o $@ $^

debug: debug.o
	$(CC) $(CFLAGS) -o $@ $^

debug2: debug2.o
	$(CC) $(CFLAGS) -o $@ $^

demo_timerfd: demo_timerfd.o
	$(CC) $(CFLAGS) -o $@ $^


real_timer: real_timer.o
	$(CC) $(CFLAGS) -o $@ $^

timed_read: timed_read.o
	$(CC) $(CFLAGS) -o $@ $^

t_nanosleep: t_nanosleep.o
	$(CC) $(CFLAGS) -o $@ $^

ptmr_sigev_thread: ptmr_sigev_thread.o
	$(CC) $(CFLAGS) -o $@ $^



clock_nanosleep.o: clock_nanosleep.c
	$(CC) $(CFLAGS) -c $<

debug.o: debug.c
	$(CC) $(CFLAGS) -c $<

debug2.o: debug2.c
	$(CC) $(CFLAGS) -c $<

demo_timerfd.o: demo_timerfd.c
	$(CC) $(CFLAGS) -c $<

itimerspec_from_str.o: itimerspec_from_str.c
	$(CC) $(CFLAGS) -c $<

timed_read.o: timed_read.c
	$(CC) $(CFLAGS) -c $<

t_nanosleep.o: t_nanosleep.c
	$(CC) $(CFLAGS) -c $<

ptmr_sigev_thread.o: ptmr_sigev_thread.c
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o clock_nanosleep debug debug2 demo_timerfd \
                 real_timer timed_read \
                t_nanosleep ptmr_sigev_thread
