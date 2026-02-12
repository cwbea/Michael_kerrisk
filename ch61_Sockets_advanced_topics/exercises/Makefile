CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: ex4_ephemeral_port ex5_is_shell_sv ex5_is_shell_cl ex6_dual_socket_server \
	ex6_dual_socket_client

#binary
ex4_ephemeral_port: ex4_ephemeral_port.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_is_shell_sv: ex5_is_shell_sv.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_is_shell_cl: ex5_is_shell_cl.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_dual_socket_server: ex6_dual_socket_server.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_dual_socket_client: ex6_dual_socket_client.o
	$(CC) $(CFLAGS) -o $@ $^


#obj
ex2_my_pipe.o: ex2_my_pipe.c 
	$(CC) $(CFLAGS) -c $<

ex3_my_sendfile.o: ex3_my_sendfile.c
	$(CC) $(CFLAGS) -c $<

ex4_ephemeral_port.o: ex4_ephemeral_port.c
	$(CC) $(CFLAGS) -c $<

ex5_is_shell_sv.o: ex5_is_shell_sv.c
	$(CC) $(CFLAGS) -c $<

ex5_is_shell_cl.o: ex5_is_shell_cl.c
	$(CC) $(CFLAGS) -c $<

ex6_dual_socket_server.o: ex6_dual_socket_server.c
	$(CC) $(CFLAGS) -c $<

ex6_dual_socket_client.o: ex6_dual_socket_client.c
	$(CC) $(CFLAGS) -c $<


clean:
	rm -f *.o ex4_ephemeral_port ex5_is_shell_sv ex5_is_shell_cl \
		  ex6_dual_socket_server ex6_dual_socket_client


