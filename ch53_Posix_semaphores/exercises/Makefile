CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -pthread -lrt

# Programs that DON'T need tlpi_hdr.o (standalone)
STANDALONE_TARGETS = ex1_threaded_xfr ex4_posix_benchmark ex4_sysv_sem_benchmark

# Programs that DO need tlpi_hdr.o
TLPI_TARGETS = ex2_psem_create ex2_sem_timedwait ex2_psem_post ex2_psem_unlink 

# All targets combined
TARGETS = $(STANDALONE_TARGETS) $(TLPI_TARGETS)

all: $(TARGETS)

# Rule for standalone programs (no tlpi_hdr.o needed)
$(STANDALONE_TARGETS): %: %.o
	$(CC) -o $@ $< $(LDFLAGS)

# Rule for programs that need tlpi_hdr. o (only runs if TLPI_TARGETS is not empty)
ifneq ($(TLPI_TARGETS),)
$(TLPI_TARGETS): %: %.o tlpi_hdr.o
	$(CC) -o $@ $^ $(LDFLAGS)

$(addsuffix .o, $(TLPI_TARGETS)): tlpi_hdr.h
endif

# Make benchmark programs depend on the shared header
ex4_posix_benchmark.o: ex4_posix_benchmark.c ex4_semaphore_benchmark.h
ex4_sysv_benchmark.o: ex4_sysv_sem_benchmark.c ex4_semaphore_benchmark.h

# Pattern rule: compiles any .c file into a .o (object) file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean targets: removes all compiled files
clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean

# Disable built-in implicit rules
.SUFFIXES:

# Prevent Make from deleting intermediate . o files
.PRECIOUS: %.o
