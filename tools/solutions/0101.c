//// h
/* Returns whether the tree is a mirror image of itself. */
bool is_symmetric(const TreeNode *root);
//// v1
bool is_symmetric(const TreeNode *root) {
    if (!root) return true;
    /* every node adds at most two pointers to the queue */
    const TreeNode **queue = xmalloc((size_t)(2 * tree_size(root) + 2) * sizeof *queue);
    int head = 0, tail = 0;
    bool symmetric = true;
    queue[tail++] = root->left;
    queue[tail++] = root->right;
    while (head < tail && symmetric) {
        const TreeNode *a = queue[head++], *b = queue[head++];
        if (!a && !b) continue;
        if (!a || !b || a->val != b->val) {
            symmetric = false;
        } else {
            queue[tail++] = a->left;
            queue[tail++] = b->right;
            queue[tail++] = a->right;
            queue[tail++] = b->left;
        }
    }
    free(queue);
    return symmetric;
}
//// v2
static bool mirror(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}

bool is_symmetric(const TreeNode *root) {
    return !root || mirror(root->left, root->right);
}
//// sub
**O(w)** — the queue holds about one level. => **O(n)** — the queue array has room for all pairs; only about one level waits at the same time.
//// test
static bool symmetric_and_free(TreeNode *root) {
    bool symmetric = is_symmetric(root);
    tree_free(root);
    return symmetric;
}

TEST(symmetric) {
    CHECK(symmetric_and_free(TREE(1, 2, 2, 3, 4, 4, 3)));
}

TEST(not_symmetric) {
    CHECK(!symmetric_and_free(TREE(1, 2, 2, NIL, 3, NIL, 3)));
}

TEST(single) {
    CHECK(symmetric_and_free(TREE(1)));
}
