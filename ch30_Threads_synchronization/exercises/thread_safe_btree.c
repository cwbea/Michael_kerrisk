#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "thread_safe_btree.h"

// Helper: Create a new node
static Node* create_node(char *key, void *value) {
    Node *node = malloc(sizeof(Node));
    if (!node) return NULL;

    node->key = strdup(key);
    node->value = value;
    node->left = node->right = NULL;
    pthread_mutex_init(&node->lock, NULL);

    return node;
}

// Initialize tree
void initialize(Tree *tree) {
    tree->root = NULL;
    pthread_mutex_init(&tree->lock, NULL);
}

// Lookup
bool lookup(Tree *tree, char *key, void **value) {
    pthread_mutex_lock(&tree->lock);

    Node *current = tree->root;
    if (current) pthread_mutex_lock(&current->lock);

    pthread_mutex_unlock(&tree->lock);

    while (current) {
        int cmp = strcmp(key, current->key);

        if (cmp == 0) {
            *value = current->value;
            pthread_mutex_unlock(&current->lock);
            return true;
        }

        Node *next = (cmp < 0) ? current->left : current->right;
        if (next) pthread_mutex_lock(&next->lock);

        pthread_mutex_unlock(&current->lock);
        current = next;
    }

    return false;
}

// Add
bool add(Tree *tree, char *key, void *value) {
    pthread_mutex_lock(&tree->lock);

    if (tree->root == NULL) {
        tree->root = create_node(key, value);
        pthread_mutex_unlock(&tree->lock);
        return tree->root != NULL;
    }

    Node *parent = tree->root;
    pthread_mutex_lock(&parent->lock);
    pthread_mutex_unlock(&tree->lock);

    while (1) {
        int cmp = strcmp(key, parent->key);

        if (cmp == 0) {
            parent->value = value;
            pthread_mutex_unlock(&parent->lock);
            return true;
        }

        Node **child = (cmp < 0) ? &parent->left : &parent->right;

        if (*child == NULL) {
            *child = create_node(key, value);
            pthread_mutex_unlock(&parent->lock);
            return *child != NULL;
        } else {
            Node *next = *child;
            pthread_mutex_lock(&next->lock);
            pthread_mutex_unlock(&parent->lock);
            parent = next;
        }
    }
}

// Helper: Find minimum
static Node* find_min(Node *node) {
    while (node->left) {
        node = node->left;
    }
    return node;
}

// Delete
bool delete(Tree *tree, char *key) {
    pthread_mutex_lock(&tree->lock);

    Node *parent = NULL;
    Node *current = tree->root;
    if (current) pthread_mutex_lock(&current->lock);

    pthread_mutex_unlock(&tree->lock);

    while (current) {
        int cmp = strcmp(key, current->key);

        if (cmp == 0) {
            if (!current->left || !current->right) {
                Node *child = current->left ? current->left : current->right;

                if (!parent) {
                    tree->root = child;
                } else if (parent->left == current) {
                    parent->left = child;
                } else {
                    parent->right = child;
                }

                pthread_mutex_unlock(&current->lock);
                pthread_mutex_destroy(&current->lock);
                free(current->key);
                free(current);
                if (parent) pthread_mutex_unlock(&parent->lock);
                return true;
            } else {
                Node *succ = current->right;
                pthread_mutex_lock(&succ->lock);
                while (succ->left) {
                    Node *tmp = succ;
                    succ = succ->left;
                    pthread_mutex_lock(&succ->lock);
                    pthread_mutex_unlock(&tmp->lock);
                }

                free(current->key);
                current->key = strdup(succ->key);
                current->value = succ->value;

                Node *succParent = current;
                Node *succChild = succ->right;

                if (succParent->left == succ) {
                    succParent->left = succChild;
                } else {
                    succParent->right = succChild;
                }

                pthread_mutex_unlock(&current->lock);
                pthread_mutex_unlock(&succ->lock);
                pthread_mutex_destroy(&succ->lock);
                free(succ->key);
                free(succ);
                if (parent) pthread_mutex_unlock(&parent->lock);
                return true;
            }
        }

        Node *next = (cmp < 0) ? current->left : current->right;
        if (next) pthread_mutex_lock(&next->lock);

        if (parent) pthread_mutex_unlock(&parent->lock);
        parent = current;
        current = next;
    }

    if (parent) pthread_mutex_unlock(&parent->lock);
    return false;
}

// Destroy tree recursively
static void destroy_node(Node *node) {
    if (!node) return;
    destroy_node(node->left);
    destroy_node(node->right);
    pthread_mutex_destroy(&node->lock);
    free(node->key);
    free(node);
}

void destroy(Tree *tree) {
    pthread_mutex_lock(&tree->lock);
    destroy_node(tree->root);
    pthread_mutex_unlock(&tree->lock);
    pthread_mutex_destroy(&tree->lock);
}

