//// h
/* Returns the largest width of a level: the places from its first to its last node, with the empty ones between them. */
int width_of_binary_tree(const TreeNode *root);
//// v1
typedef struct {
    const TreeNode *node;
    long long position;
} Item;

int width_of_binary_tree(const TreeNode *root) {
    Item *queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    long long best = 0;
    queue[tail++] = (Item){root, 0};
    while (head < tail) {
        long long first = queue[head].position;
        best = lmax(best, queue[tail - 1].position - first + 1);
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head].node;
            long long position = queue[head].position - first; /* begins at 0 again, so it stays small */
            if (n->left) queue[tail++] = (Item){n->left, 2 * position};
            if (n->right) queue[tail++] = (Item){n->right, 2 * position + 1};
        }
    }
    free(queue);
    return (int)best;
}
//// v2
/* Positions are unsigned: in a very deep tree they wrap around, but the differences on a level stay correct. */
typedef struct {
    unsigned long long *first; /* position of the first node on each level */
    int levels;
    unsigned long long widest;
} Search;

static void visit(const TreeNode *node, int depth, unsigned long long position, Search *s) {
    if (!node) return;
    if (depth == s->levels) s->first[s->levels++] = position;
    unsigned long long width = position - s->first[depth] + 1;
    if (width > s->widest) s->widest = width;
    visit(node->left, depth + 1, 2 * position, s);
    visit(node->right, depth + 1, 2 * position + 1, s);
}

int width_of_binary_tree(const TreeNode *root) {
    Search s = {.first = xmalloc((size_t)tree_size(root) * sizeof *s.first)};
    visit(root, 0, 0, &s);
    free(s.first);
    return (int)s.widest;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
recursion depth and one entry per level; up to `n` for a chain. => recursion depth and one entry per level; up to `n` for a chain, so the array has room for `n` levels.
//// test
static int width_and_free(TreeNode *root) {
    int result = width_of_binary_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, width_and_free(TREE(1, 3, 2, 5, 3, NIL, 9)));
    CHECK_INT(7, width_and_free(TREE(1, 3, 2, 5, NIL, NIL, 9, 6, NIL, 7)));
    CHECK_INT(2, width_and_free(TREE(1, 3, 2, 5)));
}
