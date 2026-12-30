#include "vertical_traversal.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"

typedef struct {
    int col, row, val;
} Cell;

static int cmp_cell(const void *a, const void *b) {
    const Cell *p = a, *q = b;
    if (p->col != q->col) return cmp_int(&p->col, &q->col);
    return p->row != q->row ? cmp_int(&p->row, &q->row) : cmp_int(&p->val, &q->val);
}

/* Writes a record for every node to cells and returns the end. */
static Cell *collect(const TreeNode *t, int row, int col, Cell *cells) {
    if (!t) return cells;
    *cells++ = (Cell){col, row, t->val};
    cells = collect(t->left, row + 1, col - 1, cells);
    return collect(t->right, row + 1, col + 1, cells);
}

Vec2 vertical_traversal(const TreeNode *root) {
    int n = tree_size(root);
    Cell *cells = xmalloc((size_t)n * sizeof *cells);
    collect(root, 0, 0, cells);
    qsort(cells, (size_t)n, sizeof *cells, cmp_cell);
    Vec2 out = {0};
    for (int i = 0; i < n;) {
        Vec column = {0};
        for (int col = cells[i].col; i < n && cells[i].col == col; i++) vec_push(&column, cells[i].val);
        vec2_push(&out, column);
    }
    free(cells);
    return out;
}
