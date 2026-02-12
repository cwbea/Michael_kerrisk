CC = gcc
CFLAGS = -Wall -Wextra -g

EXECS = svsem_demo svsemop_multiple svsem_create svsem_good_init svsem_rm \
       svsem_info svsem_mon svsem_setall svsem_op

.PHONY: all clean

all: $(EXECS)

svsem_demo: svsem_demo.c
	$(CC) $(CFLAGS) -o $@ $^

svsemop_multiple: svsemop_multiple.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_create: svsem_create.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_good_init: svsem_good_init.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_rm: svsem_rm.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_info: svsem_info.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_mon: svsem_mon.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_setall: svsem_setall.c
	$(CC) $(CFLAGS) -o $@ $^

svsem_op: svsem_op.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(EXECS) *.o

