#include <pthread.h>   
#include <stdio.h>     
#include <stdlib.h>    


static volatile int glob = 0;   

// Thread function: increments glob "loops" times
static void *threadFunc(void *arg)
{
    // Cast the argument back to int pointer and then dereference
    int loops = *((int *) arg);
    int loc, j;

    // Each thread runs this loop
    for (j = 0; j < loops; j++) {
        loc = glob;   // Copy global value
        loc++;        // Increment local copy
        glob = loc;   // Write back to global (data race here!)
    }

    return NULL;  // Thread ends
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2;   // Thread identifiers
    int loops;          // Number of increments
    int s;              // Return status of pthread functions

    // If command-line arg given, use it, else default = 10,000,000
    loops = (argc > 1) ? atoi(argv[1]) : 10000000;

    // Create first thread
    s = pthread_create(&t1, NULL, threadFunc, &loops);
    if (s != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // Create second thread
    s = pthread_create(&t2, NULL, threadFunc, &loops);
    if (s != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // Wait for first thread to finish
    s = pthread_join(t1, NULL);
    if (s != 0) {
        perror("pthread_join");
        exit(EXIT_FAILURE);
    }

    // Wait for second thread to finish
    s = pthread_join(t2, NULL);
    if (s != 0) {
        perror("pthread_join");
        exit(EXIT_FAILURE);
    }

    // Print final result
    printf("glob = %d\n", glob);

    exit(EXIT_SUCCESS);
}

