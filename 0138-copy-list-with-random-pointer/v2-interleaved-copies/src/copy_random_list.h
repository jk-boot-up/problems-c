#ifndef COPY_RANDOM_LIST_H
#define COPY_RANDOM_LIST_H

/* List node with an extra pointer to any node of the list, or NULL. */
typedef struct Node {
    int val;
    struct Node *next;
    struct Node *random;
} Node;

/* Returns a copy that shares no node with the original. The caller frees every node. */
Node *copy_random_list(Node *head);

#endif
