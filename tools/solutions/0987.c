//// h
/*
 * The root lies in row 0 and column 0, children one row below and one column to the left or right. Returns the values of
 * each column from left to right, ordered by row and, in the same place, by value. The caller frees the result.
 */
Vec2 vertical_traversal(const TreeNode *root);
//// v1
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
//// v2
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
//// sub
Nested sorted maps => One heap per column
Insert each value into a map from column to row to a heap of values. => Insert each value into the heap of its column, ordered by row and then by value.
**Let the containers sort.** A `TreeMap` of columns holds `TreeMap`s of rows, each with a priority queue for values in the same place. Reading everything in order gives the => **Let the heaps sort.** A tree with `n` nodes has columns from `-n` to `n`, so an array holds one heap for each. The row is the first key and the value the second one. Emptying all heaps from left to right gives the
**O(n log n)** — a few logarithmic inserts per node. => **O(n log n)** — one insertion and one removal per node.
**O(n)** — the maps. => **O(n)** — the heaps.
Each column has a sorted map of rows. => Each column has a heap, ordered by row and then by value.
Read the maps from left to right and top to bottom. => Empty the heaps from left to right.
//// test
static Vec2 traversal(TreeNode *root) {
    Vec2 columns = vertical_traversal(root);
    tree_free(root);
    return columns;
}

TEST(examples) {
    CHECK_VEC2("[[9],[3,15],[20],[7]]", traversal(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_VEC2("[[4],[2],[1,5,6],[3],[7]]", traversal(TREE(1, 2, 3, 4, 5, 6, 7)));
    CHECK_VEC2("[[4],[2],[1,5,6],[3],[7]]", traversal(TREE(1, 2, 3, 4, 6, 5, 7)));
}
