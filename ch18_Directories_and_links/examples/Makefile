CC=gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all

all: chdir chroot fchdir getcwd list_files mkdir_remove nftw openat \
     readdir readdir_pthread read_sym_link rename t_dirbasename \
     t_unlink view_symlink

chdir: chdir.o
	$(CC) $(CFLAGS) -o $@ $^

chroot: chroot.o
	$(CC) $(CFLAGS) -o $@ $^

fchdir: fchdir.o
	$(CC) $(CFLAGS) -o $@ $^

getcwd: getcwd.o
	$(CC) $(CFLAGS) -o $@ $^

list_files: list_files.o
	$(CC) $(CFLAGS) -o $@ $^

mkdir_remove: mkdir_remove.o
	$(CC) $(CFLAGS) -o $@ $^

nftw: nftw.o
	$(CC) $(CFLAGS) -o $@ $^

openat: openat.o
	$(CC) $(CFLAGS) -o $@ $^

readdir: readdir.o
	$(CC) $(CFLAGS) -o $@ $^

readdir_pthread: readdir_pthread.o
	$(CC) $(CFLAGS) -o $@ $^

read_sym_link: read_sym_link.o
	$(CC) $(CFLAGS) -o $@ $^

rename: rename.o
	$(CC) $(CFLAGS) -o $@ $^

t_dirbasename: t_dirbasename.o
	$(CC) $(CFLAGS) -o $@ $^

t_unlink: t_unlink.o
	$(CC) $(CFLAGS) -o $@ $^

view_symlink: view_symlink.o
	$(CC) $(CFLAGS) -o $@ $^

# Clean up object files and executables
clean:
	rm -f *.o chdir chroot fchdir getcwd list_files mkdir_remove nftw \
		openat readdir readdir_pthread read_sym_link rename t_dirbasename \
		t_unlink view_symlink

