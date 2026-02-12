#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include "thread_safe_btree.h"

Tree myTree;

// --------------------------
// Thread function: insert keys
// Each thread will insert some key-value pairs into the tree
// --------------------------
void* thread_insert(void *arg) {
    char *threadName = (char*)arg;

    // Insert 3 key-value pairs from this thread
    for (int i = 0; i < 3; i++) {
        char key[32];
        sprintf(key, "%s-key%d", threadName, i); // Build a unique key like "T1-key0"

        char *value = (char*)malloc(32); // Allocate memory for value
        sprintf(value, "%s-value%d", threadName, i); // e.g. "T1-value0"

        // Add key-value into the tree (thread-safe)
        add(&myTree, key, value);

        printf("[%s] Inserted (%s -> %s)\n", threadName, key, value);

        sleep(1); // Small delay to let other threads work
    }

    return NULL;
}



void* thread_lookup(void *arg) {
    char *threadName = (char*)arg; 

    // Try to lookup keys that might exist
    for (int i = 0; i < 3; i++) {
        char key[32];
        sprintf(key, "T1-key%d", i); // Keys inserted by T1

        void *value;
        if (lookup(&myTree, key, &value)) {
            printf("[%s] Lookup found (%s -> %s)\n", threadName, key, (char*)value);
        } else {
            printf("[%s] Lookup did NOT find key %s\n", threadName, key);
        }

        sleep(1); // Small delay
    }

    return NULL;
}

// --------------------------
// Thread function: delete keys
// --------------------------
void* thread_delete(void *arg) {
    char *threadName = (char*)arg;

    // Delete some keys that might exist
    for (int i = 0; i < 3; i++) {
        char key[32];
        sprintf(key, "T1-key%d", i); // Try deleting keys from T1

        delete(&myTree, key);
        printf("[%s] Deleted key %s\n", threadName, key);

        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize the global tree before using
    initialize(&myTree);

    // Thread handles
    pthread_t t1, t2, t3;

    // Create an inserter thread
    pthread_create(&t1, NULL, thread_insert, "T1");

    // Create a lookup thread
    pthread_create(&t2, NULL, thread_lookup, "T2");

    // Create a deleter thread
    pthread_create(&t3, NULL, thread_delete, "T3");

    // Wait for all threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("All threads finished.\n");
    return 0;
}

