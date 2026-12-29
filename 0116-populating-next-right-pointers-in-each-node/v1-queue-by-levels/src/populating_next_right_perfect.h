#ifndef POPULATING_NEXT_RIGHT_PERFECT_H
#define POPULATING_NEXT_RIGHT_PERFECT_H

typedef struct Node {
    int val;
    struct Node *left, *right;
    struct Node *next; /* the right neighbour on the same level, or NULL; NULL everywhere at first */
} Node;

/* Sets next in all nodes of a tree in which all levels are full. root may be NULL. */
void connect(Node *root);

#endif
