# Makefile for File Locking Exercises
# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS =

# Common object files (shared utilities)
COMMON_OBJS = curr_time.o tlpi_hdr.o ex5_lock_utils.o

# All executables
EXECUTABLES = ex2_flock \
              ex4_i_fcntl_locking \
              ex4_t_flock \
              ex5_lock_tester_program \
              ex5_locker_program \
              ex6_test_lock_starvation \
              ex7_i_fcntl_locking \
              ex8_i_fcntl_locking \
              ex9_deadlk \
              ex9b_deadlk \
              ex10_lockfile_1

# Default target:  build all executables
all: $(EXECUTABLES)

# Individual executable rules

ex2_flock: ex2_flock.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex4_i_fcntl_locking: ex4_i_fcntl_locking.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex4_t_flock: ex4_t_flock.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex5_lock_tester_program: ex5_lock_tester_program.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex5_locker_program: ex5_locker_program.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex6_test_lock_starvation: ex6_test_lock_starvation.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex7_i_fcntl_locking: ex7_i_fcntl_locking.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex8_i_fcntl_locking: ex8_i_fcntl_locking.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex9_deadlk:  ex9_deadlk.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex9b_deadlk:  ex9b_deadlk.o $(COMMON_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

ex10_lockfile_1: ex10_lockfile_1.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Object file rules (automatic)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencies (header files)
curr_time.o: curr_time.c curr_time.h
tlpi_hdr.o: tlpi_hdr.c tlpi_hdr.h
ex5_lock_utils.o: ex5_lock_utils.c ex5_common.h tlpi_hdr.h

ex2_flock.o: ex2_flock.c tlpi_hdr.h
ex4_i_fcntl_locking.o: ex4_i_fcntl_locking.c tlpi_hdr.h
ex4_t_flock.o: ex4_t_flock.c tlpi_hdr.h
ex5_lock_tester_program.o: ex5_lock_tester_program.c ex5_common.h tlpi_hdr.h
ex5_locker_program.o: ex5_locker_program.c ex5_common.h tlpi_hdr.h
ex6_test_lock_starvation.o: ex6_test_lock_starvation.c tlpi_hdr.h
ex7_i_fcntl_locking.o: ex7_i_fcntl_locking.c tlpi_hdr.h
ex8_i_fcntl_locking.o: ex8_i_fcntl_locking.c tlpi_hdr.h
ex9_deadlk.o: ex9_deadlk.c tlpi_hdr.h
ex9b_deadlk.o: ex9b_deadlk.c tlpi_hdr.h
ex10_lockfile_1.o: ex10_lockfile_1.c

# Clean up build artifacts
clean:
	rm -f $(EXECUTABLES) *.o

# Clean everything including test files
distclean: clean
	rm -f *.dat *.lock core

# Rebuild everything from scratch
rebuild: clean all

# Install (optional - customize path)
install: all
	@echo "Installing executables to /usr/local/bin"
	@mkdir -p /usr/local/bin
	@cp $(EXECUTABLES) /usr/local/bin/
	@echo "Installation complete"

# Uninstall
uninstall:
	@echo "Removing executables from /usr/local/bin"
	@cd /usr/local/bin && rm -f $(EXECUTABLES)
	@echo "Uninstall complete"

# Help target
help:
	@echo "Available targets:"
	@echo "  all       - Build all executables (default)"
	@echo "  clean     - Remove executables and object files"
	@echo "  distclean - Remove all build artifacts and test files"
	@echo "  rebuild   - Clean and rebuild everything"
	@echo "  install   - Install executables to /usr/local/bin"
	@echo "  uninstall - Remove executables from /usr/local/bin"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Individual executables:"
	@for exe in $(EXECUTABLES); do echo "  $$exe"; done

# Test targets (optional)
test: all
	@echo "Running basic tests..."
	@./ex10_lockfile_1 /tmp/test_makefile.lock && echo "ex10_lockfile_1 works" || echo "           "ex10_lockfile_1 failed"
	@rm -f /tmp/test_makefile.lock
	@echo "Add more tests as needed..."

# Phony targets (not files)
.PHONY: all clean distclean rebuild install uninstall help test
