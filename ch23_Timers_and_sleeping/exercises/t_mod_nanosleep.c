#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <signal.h>
#include <errno.h>

// Simple SIGINT handler: just return so sleep gets interrupted
static void sigintHandler(int signalNumber)
{
    return;
}

int main(int argc, char *argv[])
{
    struct timeval startTime, endTime;
    struct timespec requestTime, targetTime;
    struct sigaction action;
    int sleepResult;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <secs> <nanosecs>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Parse requested sleep time from command line
    requestTime.tv_sec = strtol(argv[1], NULL, 10);
    requestTime.tv_nsec = strtol(argv[2], NULL, 10);

    // Install SIGINT handler
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    action.sa_handler = sigintHandler;
    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    // Record start time (for elapsed calculation)
    if (gettimeofday(&startTime, NULL) == -1) {
        perror("gettimeofday");
        exit(EXIT_FAILURE);
    }

    // Get current absolute time as baseline
    if (clock_gettime(CLOCK_REALTIME, &targetTime) == -1) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }

    // Compute the *absolute* time we want to sleep until
    targetTime.tv_sec += requestTime.tv_sec;
    targetTime.tv_nsec += requestTime.tv_nsec;
    if (targetTime.tv_nsec >= 1000000000) {
        targetTime.tv_sec += 1;
        targetTime.tv_nsec -= 1000000000;
    }

    for (;;) {
        // Sleep until the absolute target time
        sleepResult = clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &targetTime, NULL);

        if (sleepResult != 0 && sleepResult != EINTR) {
            // Some real error
            errno = sleepResult;
            perror("clock_nanosleep");
            exit(EXIT_FAILURE);
        }

        if (gettimeofday(&endTime, NULL) == -1) {
            perror("gettimeofday");
            exit(EXIT_FAILURE);
        }

        double elapsed = (endTime.tv_sec - startTime.tv_sec) +
                         (endTime.tv_usec - startTime.tv_usec) / 1000000.0;
        printf("Slept for: %9.6f secs\n", elapsed);

        if (sleepResult == 0) {
            // Finished sleeping full duration
            break;
        }

        // If interrupted, just retry: TIMER_ABSTIME ensures we continue
        // towards the same absolute targetTime.
        printf("Interrupted by signal, retrying...\n");
    }

    printf("Sleep complete\n");
    exit(EXIT_SUCCESS);
}

