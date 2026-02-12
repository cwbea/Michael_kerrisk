#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sched.h>
#include <unistd.h>
#include <sys/types.h>

void usage(const char *progName) {
    fprintf(stderr, "Usage: %s policy priority [pid...]\n", progName);
    fprintf(stderr, "Policy can be:\n");
    fprintf(stderr, "  r = SCHED_RR (Round Robin)\n");
    fprintf(stderr, "  f = SCHED_FIFO (First In First Out)\n");
    fprintf(stderr, "  o = SCHED_OTHER (Normal)\n");
#ifdef SCHED_BATCH
    fprintf(stderr, "  b = SCHED_BATCH\n");
#endif
#ifdef SCHED_IDLE
    fprintf(stderr, "  i = SCHED_IDLE\n");
#endif
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int policy;
    struct sched_param sp;

    if (argc < 3 || strchr("rfo", argv[1][0]) == NULL)
        usage(argv[0]);

    switch (argv[1][0]) {
        case 'r': policy = SCHED_RR; break;
        case 'f': policy = SCHED_FIFO; break;
        default:  policy = SCHED_OTHER; break;
    }

    sp.sched_priority = atoi(argv[2]);

    for (int j = 3; j < argc; j++) {
        pid_t pid = (pid_t) atol(argv[j]);
        if (sched_setscheduler(pid, policy, &sp) == -1) {
            perror("sched_setscheduler");
            exit(EXIT_FAILURE);
        }
    }

    exit(EXIT_SUCCESS);
}

