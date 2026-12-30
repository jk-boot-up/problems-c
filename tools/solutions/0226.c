//// h
/* Mirrors the tree in place and returns its root. */
TreeNode *invert_tree(TreeNode *root);
//// v1
TreeNode *invert_tree(TreeNode *root) {
    if (!root) return NULL;
    TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        TreeNode *n = queue[head++], *t = n->left;
        n->left = n->right;
        n->right = t;
        if (n->left) queue[tail++] = n->left;
        if (n->right) queue[tail++] = n->right;
    }
    free(queue);
    return root;
}
//// v2
TreeNode *invert_tree(TreeNode *root) {
    if (!root) return NULL;
    TreeNode *left = invert_tree(root->left);
    root->left = invert_tree(root->right);
    root->right = left;
    return root;
}
//// sub
**O(w)** — the widest level sits in the queue. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
TEST(full) {
    CHECK_TREE("[4,7,2,9,6,3,1]", invert_tree(TREE(4, 2, 7, 1, 3, 6, 9)));
}

TEST(small) {
    CHECK_TREE("[2,3,1]", invert_tree(TREE(2, 1, 3)));
}

TEST(empty) {
    CHECK(invert_tree(NULL) == NULL);
}
