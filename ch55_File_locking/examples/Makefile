CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -pthread -lrt

# Standalone programs (compile single .c file)
STANDALONE_TARGETS =

# TLPI programs (need tlpi_hdr.c and other dependencies)
TLPI_TARGETS = t_flock i_fcntl_locking 

TARGETS = $(STANDALONE_TARGETS) $(TLPI_TARGETS)

#default target to build all programs
all: $(TARGETS)

# Rule for standalone targets (single object file)
$(STANDALONE_TARGETS): %: %.o
	$(CC) -o $@ $< $(LDFLAGS)

# Rule for TLPI targets (multiple object files)
# Link t_flock.o + tlpi_hdr.o + curr_time.o into executable
$(TLPI_TARGETS): %: %.o tlpi_hdr.o curr_time.o
	$(CC) -o $@ $^ $(LDFLAGS)

# Make TLPI target object files depend on tlpi_hdr.h
$(addsuffix .o, $(TLPI_TARGETS)): tlpi_hdr.h

# (header dependency)
t_flock.o: curr_time.h tlpi_hdr.h
i_fcntl_locking.o: tlpi_hdr.h



# Make tlpi_hdr.o depend on its header
tlpi_hdr.o: tlpi_hdr.h

# Make helper functions depend on its header
curr_time.o: curr_time.h
region_locking.o: region_locking.h

# Pattern rule: compiles any .c file into a .o (object) file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up generated files
clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean

# Disable built-in implicit rules
.SUFFIXES: 

# Keep object files (don't delete intermediate files)
.PRECIOUS: %.o
