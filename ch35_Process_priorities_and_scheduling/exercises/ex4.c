#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>

#define BUF_SIZE 4096
#define TOTAL_BYTES (100 * 1024 * 1024)

void set_cpu_affinity(int cpu) {
    cpu_set_t mask;
    CPU_ZERO(&mask);
    CPU_SET(cpu, &mask);
    if (sched_setaffinity(0, sizeof(mask), &mask) == -1) {
        perror("sched_setaffinity");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    int fd[2];
    pid_t pid;
    char *write_buf, *read_buf;
    ssize_t n;
    size_t total;
    struct timespec start, end;
    double elapsed;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <parent_cpu> <child_cpu>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int parent_cpu = atoi(argv[1]);
    int child_cpu  = atoi(argv[2]);

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        set_cpu_affinity(child_cpu);
        read_buf = malloc(BUF_SIZE);
        if (!read_buf) {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        close(fd[1]);
        total = 0;
        while ((n = read(fd[0], read_buf, BUF_SIZE)) > 0) {
            total += n;
        }
        close(fd[0]);
        free(read_buf);
        exit(EXIT_SUCCESS);
    }

    set_cpu_affinity(parent_cpu);
    write_buf = malloc(BUF_SIZE);
    if (!write_buf) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    memset(write_buf, 'A', BUF_SIZE);
    close(fd[0]);

    clock_gettime(CLOCK_MONOTONIC, &start);
    total = 0;
    while (total < TOTAL_BYTES) {
        n = write(fd[1], write_buf, BUF_SIZE);
        if (n == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        total += n;
    }
    close(fd[1]);
    waitpid(pid, NULL, 0);
    clock_gettime(CLOCK_MONOTONIC, &end);

    elapsed = (end.tv_sec - start.tv_sec) +
              (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Transferred %d MB in %.3f seconds (Parent CPU=%d, Child CPU=%d)\n",
           TOTAL_BYTES / (1024 * 1024), elapsed, parent_cpu, child_cpu);

    free(write_buf);
    return 0;
}

