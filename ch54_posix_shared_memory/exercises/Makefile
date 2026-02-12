# Compiler and flags
CC = gcc                                    # GNU C Compiler
CFLAGS = -Wall -Wextra -g -std=c99 -D_XOPEN_SOURCE=700  # Add feature test macro
LDFLAGS = -lrt -lpthread                    # Link realtime and pthread libraries

# Object files
OBJS = tlpi_hdr.o ex1_posix_shm_xfr.o      # Common object files used by both programs

# Executable targets (MUST match your file names!)
TARGETS = ex1_posix_shm_xfr_writer ex1_posix_shm_xfr_reader

# Default target: build all executables
all: $(TARGETS)

# Rule to build writer executable (target name MATCHES executable name)
ex1_posix_shm_xfr_writer: ex1_posix_shm_xfr_writer.o $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)               # $@ = target, $^ = all dependencies

# Rule to build reader executable (target name MATCHES executable name)
ex1_posix_shm_xfr_reader: ex1_posix_shm_xfr_reader.o $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)               # Link with required libraries

# Rule to compile . c files to .o files
%.o: %.c ex1_posix_shm_xfr.h tlpi_hdr. h
	$(CC) $(CFLAGS) -c $<                   # $< = first dependency (. c file)

# Clean up compiled files
clean:
	rm -f $(TARGETS) *.o                    # Remove executables and object files
	rm -f /dev/shm/shm_xfr /dev/shm/sem.*  # Clean POSIX IPC objects

# Phony targets (not actual files)
.PHONY: all clean
