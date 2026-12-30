//// h
/* Returns the average of every level, from top to bottom, and stores their number. The caller frees the array. */
double *average_of_levels(const TreeNode *root, int *out_n);
//// v1
double *average_of_levels(const TreeNode *root, int *out_n) {
    int size = tree_size(root), head = 0, tail = 0, levels = 0;
    const TreeNode **queue = xmalloc((size_t)size * sizeof *queue);
    double *out = xmalloc((size_t)size * sizeof *out);
    queue[tail++] = root;
    while (head < tail) {
        int width = tail - head;
        long long sum = 0;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            sum += n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        out[levels++] = (double)sum / width;
    }
    free(queue);
    *out_n = levels;
    return out;
}
//// v2
typedef struct {
    double sum;
    int nodes;
} Level;

static void visit(const TreeNode *node, int depth, Level *levels, int *count) {
    if (!node) return;
    if (depth == *count) ++*count;
    levels[depth].sum += node->val;
    levels[depth].nodes++;
    visit(node->left, depth + 1, levels, count);
    visit(node->right, depth + 1, levels, count);
}

double *average_of_levels(const TreeNode *root, int *out_n) {
    Level *levels = xcalloc((size_t)tree_size(root), sizeof *levels);
    int count = 0;
    visit(root, 0, levels, &count);
    double *out = xmalloc((size_t)count * sizeof *out);
    for (int i = 0; i < count; i++) out[i] = levels[i].sum / levels[i].nodes;
    free(levels);
    *out_n = count;
    return out;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
recursion and one entry per level, up to `n`. => recursion and one entry per level, up to `n`; for simplicity the array has room for `n` levels.
//// test
TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    int n;
    double *out = average_of_levels(root, &n);
    CHECK_INT(3, n);
    CHECK_NEAR(3.0, out[0]);
    CHECK_NEAR(14.5, out[1]);
    CHECK_NEAR(11.0, out[2]);
    free(out);
    tree_free(root);
}

TEST(no_overflow) {
    TreeNode *root = TREE(2147483647, 2147483647, 2147483647);
    int n;
    double *out = average_of_levels(root, &n);
    CHECK_INT(2, n);
    CHECK_NEAR(2147483647.0, out[1]);
    free(out);
    tree_free(root);
}
