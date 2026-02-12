#ifndef THREAD_SAFE_BTREE_H
#define THREAD_SAFE_BTREE_H

#include <pthread.h>
#include <stdbool.h>  

// Node structure for binary tree
typedef struct Node {
    char *key;                 // string key
    void *value;               // generic value
    struct Node *left;         // left child
    struct Node *right;        // right child
    pthread_mutex_t lock;      // per-node mutex
} Node;

// Tree structure
typedef struct {
    Node *root;                // root of tree
    pthread_mutex_t lock;      // global lock for root pointer
} Tree;

// Function prototypes
void initialize(Tree *tree);
bool add(Tree *tree, char *key, void *value);
bool delete(Tree *tree, char *key);
bool lookup(Tree *tree, char *key, void **value);
void destroy(Tree *tree);

#endif

