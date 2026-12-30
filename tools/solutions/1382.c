//// h
/*
 * Relinks the nodes of the binary search tree so that the heights below each node differ by at most one, and returns the new
 * root.
 */
TreeNode *balance_bst(TreeNode *root);
//// v1
/* Rotates left at every second node of the chain below top, count times. */
static void fold(TreeNode *top, int count) {
    TreeNode *above = top;
    for (int i = 0; i < count; i++) {
        TreeNode *node = above->right, *next = node->right;
        node->right = next->left;
        next->left = node;
        above->right = next;
        above = next;
    }
}

TreeNode *balance_bst(TreeNode *root) {
    TreeNode top = {.right = root};
    int size = 0;
    for (TreeNode *tail = &top; tail->right;) {
        TreeNode *node = tail->right, *left = node->left;
        if (!left) {
            tail = node;
            size++;
        } else { /* rotate right */
            node->left = left->right;
            left->right = node;
            tail->right = left;
        }
    }
    int full = 1; /* size of the largest perfect tree that fits */
    while (2 * full + 1 <= size) full = 2 * full + 1;
    fold(&top, size - full);
    for (int count = full / 2; count > 0; count /= 2) fold(&top, count);
    return top.right;
}
//// v2
/* Writes the nodes in sorted order to out and returns the end. */
static TreeNode **collect(TreeNode *node, TreeNode **out) {
    if (!node) return out;
    out = collect(node->left, out);
    *out++ = node;
    return collect(node->right, out);
}

static TreeNode *build(TreeNode **sorted, int from, int to) {
    if (from > to) return NULL;
    int mid = from + (to - from) / 2;
    TreeNode *root = sorted[mid];
    root->left = build(sorted, from, mid - 1);
    root->right = build(sorted, mid + 1, to);
    return root;
}

TreeNode *balance_bst(TreeNode *root) {
    int n = tree_size(root);
    TreeNode **sorted = xmalloc((size_t)n * sizeof *sorted);
    collect(root, sorted);
    root = build(sorted, 0, n - 1);
    free(sorted);
    return root;
}
//// test
static int height(const TreeNode *t, Vec *order) {
    if (!t) return 0;
    int l = height(t->left, order);
    vec_push(order, t->val);
    int r = height(t->right, order);
    CHECK(abs(l - r) <= 1);
    return imax(l, r) + 1;
}

static void check(int expected, const char *values, TreeNode *root) {
    Vec order = {0};
    root = balance_bst(root);
    CHECK_INT(expected, height(root, &order));
    CHECK_VEC(values, order);
    tree_free(root);
}

TEST(examples) {
    check(3, "[1,2,3,4]", TREE(1, NIL, 2, NIL, 3, NIL, 4));
    check(2, "[1,2,3]", TREE(2, 1, 3));
    check(3, "[3,4,5,6,7]", TREE(6, 5, 7, 4, NIL, NIL, NIL, 3));
    check(1, "[8]", TREE(8));
}
