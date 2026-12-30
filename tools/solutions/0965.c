//// h
/* Returns whether all nodes of the tree (at least one) have the same value. */
bool is_unival_tree(const TreeNode *root);
//// v1
bool is_unival_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool same = true;
    queue[tail++] = root;
    while (head < tail && same) {
        const TreeNode *node = queue[head++];
        same = node->val == root->val;
        if (node->left) queue[tail++] = node->left;
        if (node->right) queue[tail++] = node->right;
    }
    free(queue);
    return same;
}
//// v2
static bool all(const TreeNode *t, int value) {
    return !t || (t->val == value && all(t->left, value) && all(t->right, value));
}

bool is_unival_tree(const TreeNode *root) { return all(root, root->val); }
//// test
static void check(bool expected, TreeNode *root) {
    CHECK(is_unival_tree(root) == expected);
    tree_free(root);
}

TEST(examples) {
    check(true, TREE(1, 1, 1, 1, 1, NIL, 1));
    check(false, TREE(2, 2, 2, 5, 2));
    check(true, TREE(3));
}
