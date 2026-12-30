#include "construct_quad_tree.h"

#include <stdbool.h>

#include "alloc.h"

static Node *new_node(Node content) {
    Node *node = xmalloc(sizeof *node);
    *node = content;
    return node;
}

static bool uniform(int n, int g[n][n], int r, int c, int size) {
    for (int i = r; i < r + size; i++) {
        for (int j = c; j < c + size; j++) {
            if (g[i][j] != g[r][c]) return false;
        }
    }
    return true;
}

static Node *build(int n, int g[n][n], int r, int c, int size) {
    if (uniform(n, g, r, c, size)) return new_node((Node){.val = g[r][c] == 1, .is_leaf = true});
    int h = size / 2;
    Node *tl = build(n, g, r, c, h), *tr = build(n, g, r, c + h, h);
    Node *bl = build(n, g, r + h, c, h), *br = build(n, g, r + h, c + h, h);
    return new_node((Node){true, false, tl, tr, bl, br});
}

Node *construct(int n, int grid[n][n]) {
    return build(n, grid, 0, 0, n);
}
