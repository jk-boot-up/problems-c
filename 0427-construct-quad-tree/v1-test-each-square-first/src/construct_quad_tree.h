#ifndef CONSTRUCT_QUAD_TREE_H
#define CONSTRUCT_QUAD_TREE_H

#include <stdbool.h>

/* Node of a quad tree: a leaf stands for a square of equal cells, any other node has four children. */
typedef struct Node {
    bool val;
    bool is_leaf;
    struct Node *top_left, *top_right, *bottom_left, *bottom_right;
} Node;

/* Builds the quad tree of an n x n grid of 0 and 1, where n is a power of two. The caller frees every node. */
Node *construct(int n, int grid[n][n]);

#endif
