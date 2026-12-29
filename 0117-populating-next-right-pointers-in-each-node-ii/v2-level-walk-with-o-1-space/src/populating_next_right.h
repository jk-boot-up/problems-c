#ifndef POPULATING_NEXT_RIGHT_H
#define POPULATING_NEXT_RIGHT_H

/* Tree node with a pointer to its right neighbour on the same level. */
typedef struct Node {
    int val;
    struct Node *left, *right, *next;
} Node;

/* Fills in every next pointer (all are NULL at first) and returns the root. */
Node *connect(Node *root);

#endif
