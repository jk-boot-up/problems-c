#include "vertical_traversal.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "tree_node.h"
#include "vec.h"

/* columns points to the heap of column 0; there are heaps on both sides of it. */
static void fill(const TreeNode *t, int row, int col, Heap *columns) {
    if (!t) return;
    heap_push(&columns[col], row, t->val, 0);
    fill(t->left, row + 1, col - 1, columns);
    fill(t->right, row + 1, col + 1, columns);
}

Vec2 vertical_traversal(const TreeNode *root) {
    int n = tree_size(root);
    Heap *heaps = xcalloc(2 * (size_t)n + 1, sizeof *heaps);
    fill(root, 0, 0, heaps + n);
    Vec2 out = {0};
    for (int i = 0; i <= 2 * n; i++) {
        if (heaps[i].len == 0) continue;
        Vec column = {0};
        while (heaps[i].len > 0) vec_push(&column, (int)heap_pop(&heaps[i]).key2);
        vec2_push(&out, column);
        heap_free(&heaps[i]);
    }
    free(heaps);
    return out;
}
