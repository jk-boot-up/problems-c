//// h
/* Returns the number of nodes on the shortest way from the root to a leaf. */
int min_depth(const TreeNode *root);
//// v1
int min_depth(const TreeNode *root) {
    if (!root) return 0;
    int left = min_depth(root->left), right = min_depth(root->right);
    if (left == 0 || right == 0) return 1 + left + right; /* only the side with a child counts */
    return 1 + imin(left, right);
}
//// v2
int min_depth(const TreeNode *root) {
    if (!root) return 0;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, depth = 1, result = 0;
    queue[tail++] = root;
    while (!result) {
        for (int level_end = tail; head < level_end && !result; head++) {
            const TreeNode *n = queue[head];
            if (!n->left && !n->right) result = depth;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        depth++;
    }
    free(queue);
    return result;
}
//// sub
**O(w)** — the widest level in the queue. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
TEST(examples) {
    TreeNode *a = TREE(3, 9, 20, NIL, NIL, 15, 7), *b = TREE(2, NIL, 3, NIL, 4, NIL, 5, NIL, 6);
    CHECK_INT(2, min_depth(a));
    CHECK_INT(5, min_depth(b));
    CHECK_INT(0, min_depth(NULL));
    tree_free(a);
    tree_free(b);
}
