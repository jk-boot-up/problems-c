#ifndef NARY_PREORDER_H
#define NARY_PREORDER_H

#include "vec.h"

/* A node with any number of children, which lie side by side in an array. */
typedef struct Node {
    int val;
    int count; /* number of children */
    const struct Node *children;
} Node;

/* Returns the values in preorder: a node, then its subtrees from left to right. root may be NULL. */
Vec preorder(const Node *root);

#endif
