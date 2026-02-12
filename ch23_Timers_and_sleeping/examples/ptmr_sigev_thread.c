#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>
#include <string.h>
#include <errno.h>

// mutex and condition variable to synchronize with main()
static pthread_mutex_t mutexLock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t conditionSignal = PTHREAD_COND_INITIALIZER;

// counter for number of expirations (all timers combined)
static int expirationCount = 0;

/* ------------------------------------------------------------------
   Simple parser for strings like:
   "5"      -> fire once after 5 seconds
   "5:2"    -> fire after 5 sec, repeat every 2 sec
------------------------------------------------------------------ */
static void itimerspecFromStr(const char *str, struct itimerspec *t)
{
    memset(t, 0, sizeof(*t));

    char *copy = strdup(str);
    if (copy == NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }

    char *colon = strchr(copy, ':');
    if (colon == NULL) {
        // only initial delay
        t->it_value.tv_sec = atoi(copy);
        t->it_interval.tv_sec = 0;
    } else {
        *colon = '\0';
        t->it_value.tv_sec = atoi(copy);
        t->it_interval.tv_sec = atoi(colon + 1);
    }

    free(copy);
}

/* ------------------------------------------------------------------
   Thread function executed when a timer expires.
   Runs in a separate thread created by the kernel.
------------------------------------------------------------------ */
static void threadFunction(union sigval signalValue)
{
    timer_t *timerIDpointer;
    int status;

    // get timer ID pointer passed in sigev_value
    timerIDpointer = signalValue.sival_ptr;

    printf("[Thread notification] Timer fired!\n");
    printf("    Timer ID = %ld\n", (long)*timerIDpointer);
    printf("    timer_getoverrun() = %d\n",
           timer_getoverrun(*timerIDpointer));

    // lock mutex
    status = pthread_mutex_lock(&mutexLock);
    if (status != 0) {
        errno = status;
        perror("pthread_mutex_lock");
        exit(EXIT_FAILURE);
    }

    // update expiration count (include overruns)
    expirationCount += 1 + timer_getoverrun(*timerIDpointer);

    // unlock mutex
    status = pthread_mutex_unlock(&mutexLock);
    if (status != 0) {
        errno = status;
        perror("pthread_mutex_unlock");
        exit(EXIT_FAILURE);
    }

    // wake up main thread
    status = pthread_cond_signal(&conditionSignal);
    if (status != 0) {
        errno = status;
        perror("pthread_cond_signal");
        exit(EXIT_FAILURE);
    }
}

/* ------------------------------------------------------------------
   Main program
------------------------------------------------------------------ */
int main(int argc, char *argv[])
{
    struct sigevent signalEvent;
    struct itimerspec timerSettings;
    timer_t *timerIDlist;
    int status, index;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s secs[:interval] ...\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // allocate space for timer IDs
    timerIDlist = calloc(argc - 1, sizeof(timer_t));
    if (timerIDlist == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    // set up how timers notify us
    signalEvent.sigev_notify = SIGEV_THREAD;
    signalEvent.sigev_notify_function = threadFunction;
    signalEvent.sigev_notify_attributes = NULL;

    for (index = 0; index < argc - 1; index++) {
        // parse input string into itimerspec
        itimerspecFromStr(argv[index + 1], &timerSettings);

        // pass pointer to timer ID in sigev_value
        signalEvent.sigev_value.sival_ptr = &timerIDlist[index];

        if (timer_create(CLOCK_REALTIME, &signalEvent,
                         &timerIDlist[index]) == -1) {
            perror("timer_create");
            exit(EXIT_FAILURE);
        }

        printf("Created Timer ID: %ld (start=%ld sec, interval=%ld sec)\n",
               (long)timerIDlist[index],
               (long)timerSettings.it_value.tv_sec,
               (long)timerSettings.it_interval.tv_sec);

        if (timer_settime(timerIDlist[index], 0,
                          &timerSettings, NULL) == -1) {
            perror("timer_settime");
            exit(EXIT_FAILURE);
        }
    }

    // lock mutex before waiting
    status = pthread_mutex_lock(&mutexLock);
    if (status != 0) {
        errno = status;
        perror("pthread_mutex_lock");
        exit(EXIT_FAILURE);
    }

    // wait forever, printing whenever timers expire
    for (;;) {
        status = pthread_cond_wait(&conditionSignal, &mutexLock);
        if (status != 0) {
            errno = status;
            perror("pthread_cond_wait");
            exit(EXIT_FAILURE);
        }

        printf("main(): expirationCount = %d\n", expirationCount);
    }
}



