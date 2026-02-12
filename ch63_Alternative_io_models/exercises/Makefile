CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: ex1_select ex2_id_echo_sv_both ex2_id_echo_cl_both ex3_mq_select_monitor \
	ex3_send_mq_msg ex5_self_pipe_poll ex6_epoll_empty_wait ex7_epoll_ready_test \
	ex8_demo_sigio_rt

#binary
ex1_select: ex1_select.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_id_echo_sv_both: ex2_id_echo_sv_both.o tlpi_hdr.o inet_sockets.o become_daemon.o 
	$(CC) $(CFLAGS) -o $@ $^

ex2_id_echo_cl_both: ex2_id_echo_cl_both.o tlpi_hdr.o inet_sockets.o become_daemon.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_mq_select_monitor: ex3_mq_select_monitor.o 
	$(CC) $(CFLAGS) -o $@ $^

ex3_send_mq_msg: ex3_send_mq_msg.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_self_pipe_poll: ex5_self_pipe_poll.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_epoll_empty_wait: ex6_epoll_empty_wait.o tlpi_hdr.o
	$(CC) $(CFLAGS) -o $@ $^

ex7_epoll_ready_test: ex7_epoll_ready_test.o
	$(CC) $(CFLAGS) -o $@ $^

ex8_demo_sigio_rt: ex8_demo_sigio_rt.o tlpi_hdr.o tty_functions.o
	$(CC) $(CFLAGS) -o $@ $^


#obj
ex1_select.o: ex1_select.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.c
	$(CC) $(CFLAGS) -c $<

inet_sockets.o: inet_sockets.c tlpi_hdr.c
	$(CC) $(CFLAGS) -c $<

become_daemon.o: become_daemon.c become_daemon.h tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex2_id_echo_sv_both.o: ex2_id_echo_sv_both.c id_echo.h tlpi_hdr.h inet_sockets.h \
                        	become_daemon.h
	$(CC) $(CFLAGS) -c $<

ex2_id_echo_cl_both.o: ex2_id_echo_cl_both.c id_echo.h tlpi_hdr.h inet_sockets.h \
	                become_daemon.h
	$(CC) $(CFLAGS) -c $<

ex3_mq_select_monitor.o: ex3_mq_select_monitor.c 
	$(CC) $(CFLAGS) -c $<

ex3_send_mq_msg.o: ex3_send_mq_msg.c
	$(CC) $(CFLAGS) -c $<

ex5_self_pipe_poll.o: ex5_self_pipe_poll.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex6_epoll_empty_wait.o: ex6_epoll_empty_wait.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $<

ex7_epoll_ready_test.o: ex7_epoll_ready_test.c 
	$(CC) $(CFLAGS) -c $<

ex8_demo_sigio_rt.o: ex8_demo_sigio_rt.c tlpi_hdr.c tty_functions.c
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o ex1_select ex2_id_echo_sv_both ex2_id_echo_cl_both \
		  ex3_mq_select_monitor ex3_send_mq_msg ex5_self_pipe_poll \
		  ex6_epoll_empty_wait ex7_epoll_ready_test \
		  ex8_demo_sigio_rt

