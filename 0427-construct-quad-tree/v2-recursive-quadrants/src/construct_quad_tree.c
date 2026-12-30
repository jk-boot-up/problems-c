#include "construct_quad_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static Node *new_node(Node content) {
    Node *node = xmalloc(sizeof *node);
    *node = content;
    return node;
}

static Node *build(int n, int g[n][n], int r, int c, int size) {
    if (size == 1) return new_node((Node){.val = g[r][c] == 1, .is_leaf = true});
    int h = size / 2;
    Node *tl = build(n, g, r, c, h), *tr = build(n, g, r, c + h, h);
    Node *bl = build(n, g, r + h, c, h), *br = build(n, g, r + h, c + h, h);
    bool leaves = tl->is_leaf && tr->is_leaf && bl->is_leaf && br->is_leaf;
    if (leaves && tl->val == tr->val && tr->val == bl->val && bl->val == br->val) {
        free(tr);
        free(bl);
        free(br);
        return tl; /* one leaf stands for all four */
    }
    return new_node((Node){true, false, tl, tr, bl, br});
}

Node *construct(int n, int grid[n][n]) {
    return build(n, grid, 0, 0, n);
}
