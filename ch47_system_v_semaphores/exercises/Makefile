CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

# Default target: Build all executables
all: ex1_svsem_op ex2_svsem_fork_sync ex3_svsem_init ex4_binary_sems_test \
	ex5_event_flag_main ex6_binsem_main ex7_svmsg_ls_main   


# Link object files into executables
ex1_svsem_op: ex1_svsem_op.o
	$(CC) $(CFLAGS) -o $@ $^

ex2_svsem_fork_sync: ex2_svsem_fork_sync.o
	$(CC) $(CFLAGS) -o $@ $^

ex3_svsem_init: ex3_svsem_init.o
	$(CC) $(CFLAGS) -o $@ $^

ex4_binary_sems_test: ex4_binary_sems_test.o ex4_binary_sems.o
	$(CC) $(CFLAGS) -o $@ $^

ex5_event_flag_main: ex5_event_flag_main.o ex5_event_flag.o
	$(CC) $(CFLAGS) -o $@ $^

ex6_binsem_main: ex6_binsem_main.o ex6_binsem.o
	$(CC) $(CFLAGS) -o $@ $^

ex7_svmsg_ls_main: ex7_svmsg_ls_main.o  ex7_svmsg_ls.o 
	$(CC) $(CFLAGS) -o $@ $^





# Compile .c files into .o files
ex1_svsem_op.o: ex1_svsem_op.c
	$(CC) $(CFLAGS) -c $<

ex2_svsem_fork_sync.o: ex2_svsem_fork_sync.c ex2_svsem_fork_sync.h
	$(CC) $(CFLAGS) -c $<

ex3_svsem_init.o: ex3_svsem_init.c
	$(CC) $(CFLAGS) -c $<

ex4_binary_sems.o: ex4_binary_sems.c ex4_binary_sems.h
	$(CC) $(CFLAGS) -c $<

ex4_binary_sems_test.o: ex4_binary_sems_test.c ex4_binary_sems.h
	$(CC) $(CFLAGS) -c $<

ex5_event_flag.o: ex5_event_flag.c ex5_event_flag.h
	$(CC) $(CFLAGS) -c $<

ex5_event_flag_main.o: ex5_event_flag_main.c ex5_event_flag.h
	$(CC) $(CFLAGS) -c $<

ex6_binsem.o: ex6_binsem.c ex6_binsem.h
	$(CC) $(CFLAGS) -c $<

ex6_binsem_main.o: ex6_binsem_main.c ex6_binsem.h
	$(CC) $(CFLAGS) -c $<

ex7_svmsg_ls.o: ex7_svmsg_ls.c ex7_svmsg_ls.h
	$(CC) $(CFLAGS) -c $<

ex7_svmsg_ls_main.o: ex7_svmsg_ls_main.c ex7_svmsg_ls.h
	$(CC) $(CFLAGS) -c $<




clean:
	rm -f *.o ex1_svsem_op ex2_svsem_fork_sync ex3_svsem_init ex4_binary_sems_test \
	       	ex5_event_flag_main ex6_binsem_main ex7_svmsg_ls_main ex6_binsem 


