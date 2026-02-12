CC = gcc
CFLAGS = -Wall -Wextra -g 
LDFLAGS = -pthread -lrt


TARGETS = psem_create psem_unlink psem_post psem_wait psem_getvalue thread_incr_psem
HELPER_OBJS = tlpi_hdr.o

all: $(TARGETS)

#pattern rule: builds each executable from its .o file + shared helper
%: %.o tlpi_hdr.o
	$(CC) -o $@ $^ $(LDFLAGS)


#pattern rule: compiles any.c file into a .o (object) file
%.o: %.c tlpi_hdr.h
	$(CC) $(CFLAGS) -c $< -o $@

#clean targets: removes all compiled files
clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean

#disable built in implicit rules
.SUFFIXES:

#prevent Make from deleting intermediate .o files
.PRECIOUS: %.o
 




