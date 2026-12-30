//// h
/* Returns the number of nodes on the longest path from the root down to a leaf. */
int max_depth(const TreeNode *root);
//// v1
int max_depth(const TreeNode *root) {
    if (!root) return 0;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, depth = 0;
    queue[tail++] = root;
    while (head < tail) {
        depth++;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return depth;
}
//// v2
int max_depth(const TreeNode *root) {
    if (!root) return 0;
    return 1 + imax(max_depth(root->left), max_depth(root->right));
}
//// sub
**O(w)** — w is the widest level (up to about n/2). => **O(n)** — the queue array has room for all nodes; only the widest level (up to about n/2) waits at the same time.
//// test
static int depth_and_free(TreeNode *root) {
    int depth = max_depth(root);
    tree_free(root);
    return depth;
}

TEST(balanced) {
    CHECK_INT(3, depth_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
}

TEST(right_only) {
    CHECK_INT(2, depth_and_free(TREE(1, NIL, 2)));
}

TEST(empty) {
    CHECK_INT(0, max_depth(NULL));
}
