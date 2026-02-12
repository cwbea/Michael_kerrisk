// test_tsd_strerror.c
// Test program for tsd_strerror()

#include "strerror_tsd.h"
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

// Thread function
void *threadFunc(void *arg) {
    int err = (int)(long)arg;   // Cast arg to int
    char *msg = tsd_strerror(err);

    printf("[Thread] Error %d → %s\n", err, msg);
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    printf("[Main] Error EINVAL → %s\n", tsd_strerror(EINVAL));

    // Create two threads with different error numbers
    pthread_create(&t1, NULL, threadFunc, (void *)(long)EPERM);
    pthread_create(&t2, NULL, threadFunc, (void *)(long)ENOENT);

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Main thread again
    printf("[Main] Error EAGAIN → %s\n", tsd_strerror(EAGAIN));

    return 0;
}

