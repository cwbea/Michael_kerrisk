#include <pthread.h>   
#include <stdio.h>    
#include <stdlib.h>   
#include <errno.h>     
#include <string.h>    

// Thread function – runs in a separate thread
void *threadFunc(void *arg) {
    printf("Thread started...\n");

    
    printf("Thread will try to join itself!\n");

    int s = pthread_join(pthread_self(), NULL);  

    
    if (s != 0) 
    {
	    printf("pthread_join failed: error %d (%s)\n", s, strerror(s));
    } 
    else 
    {
        // This branch should never happen when joining self
        printf("pthread_join succeeded (unexpected!)\n");
    }

    printf("Thread finished...\n");
    return NULL;
}

int main(void) {
    pthread_t thr;  
    int s;

    // Create a new thread running threadFunc
    s = pthread_create(&thr, NULL, threadFunc, NULL);
    if (s != 0) 
    {
        fprintf(stderr, "pthread_create failed: %s\n", strerror(s));
        exit(EXIT_FAILURE);
    }
    

    // Wait for the thread to finish
    s = pthread_join(thr, NULL);
    if (s != 0) 
    {
        fprintf(stderr, "pthread_join (main) failed: %s\n", strerror(s));
        exit(EXIT_FAILURE);
    }

    printf("Main exiting...\n");
    return 0;
}

