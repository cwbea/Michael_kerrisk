#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <sys/times.h>
#include <sys/types.h>
#include <unistd.h>

// Function consumes 3 seconds of CPU time
// Prints every 0.25s and yields every 1s
void burn_cpu()
{
    struct tms t;
    long ticks_per_sec = sysconf(_SC_CLK_TCK);
    long quarter = ticks_per_sec / 4;
    long one_sec = ticks_per_sec;
    long three_sec = 3 * ticks_per_sec;

    times(&t);
    clock_t last_print = t.tms_utime;
    clock_t last_yield = t.tms_utime;

    while (1)
    {
        times(&t);
        clock_t used = t.tms_utime;

        if (used >= three_sec)
            break;

        if ((used - last_print) >= quarter)
        {
            printf("PID %ld used %.2f sec CPU\n", (long)getpid(),
                   (double)used / ticks_per_sec);
            fflush(stdout);
            last_print = used;
        }

        if ((used - last_yield) >= one_sec)
        {
            sched_yield(); // give CPU to other process
            last_yield = used;
        }
    }
}

int main(void)
{
    struct sched_param param;
    param.sched_priority = 10;
    pid_t pid;

    // Fork first so both processes exist
    pid = fork();
    if (pid == -1)
    {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // Both processes set SCHED_FIFO
    if (sched_setscheduler(0, SCHED_FIFO, &param) == -1)
    {
        perror("sched_setscheduler failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0)
    {
        printf("Child PID %ld starting\n", (long)getpid());
        fflush(stdout);
        burn_cpu();
        printf("Child PID %ld finished\n", (long)getpid());
        fflush(stdout);
    }
    else
    {
        printf("Parent PID %ld starting\n", (long)getpid());
        fflush(stdout);
        burn_cpu();
        printf("Parent PID %ld finished\n", (long)getpid());
        fflush(stdout);
    }

    return 0;
}

