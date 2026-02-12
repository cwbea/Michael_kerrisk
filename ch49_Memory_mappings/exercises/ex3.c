#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

void sigbus_handler(int sig) {
    
    (void) sig;
    printf("Caught SIGBUS — memory access error (probably out-of-bounds write).\n");
    exit(EXIT_FAILURE);
}

void sigsegv_handler(int sig) {
    (void) sig;
    printf("Caught SIGSEGV — illegal memory access (segmentation fault).\n");
    exit(EXIT_FAILURE);
}

int main(void) {
    // Set signal handlers
    signal(SIGBUS, sigbus_handler);
    signal(SIGSEGV, sigsegv_handler);

    size_t map_size = 4096;

    // For SIGBUS (step 3)
    int fd = open("testfile.bin", O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    ftruncate(fd, 1024); // make the file small

    char *addr = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
                      MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    // Trigger SIGBUS by writing past the file end
    addr[2000] = 'X'; // Out-of-bounds write

    // For SIGSEGV (step 5)
    munmap(addr, 2048); // Unmap last 2 KB
    addr[3000] = 'Z'; // Touch unmapped memory → SIGSEGV

    close(fd);
}

