#ifndef NARY_MAX_DEPTH_H
#define NARY_MAX_DEPTH_H

/* A node with any number of children, which lie side by side in an array. */
typedef struct Node {
    int val;
    int count; /* number of children */
    const struct Node *children;
} Node;

/* Returns the number of levels of the tree; root may be NULL. */
int max_depth(const Node *root);

#endif
