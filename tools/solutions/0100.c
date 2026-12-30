//// h
/* Returns whether both trees have the same shape and values. */
bool is_same_tree(const TreeNode *p, const TreeNode *q);
//// v1
bool is_same_tree(const TreeNode *p, const TreeNode *q) {
    /* every node of p adds at most two pairs to the queue */
    const TreeNode *(*queue)[2] = xmalloc((size_t)(2 * tree_size(p) + 1) * sizeof *queue);
    int head = 0, tail = 0;
    bool same = true;
    queue[tail][0] = p;
    queue[tail++][1] = q;
    while (head < tail && same) {
        const TreeNode *a = queue[head][0], *b = queue[head++][1];
        if (!a && !b) continue;
        same = a && b && a->val == b->val;
        if (!same) break;
        queue[tail][0] = a->left;
        queue[tail++][1] = b->left;
        queue[tail][0] = a->right;
        queue[tail++][1] = b->right;
    }
    free(queue);
    return same;
}
//// v2
bool is_same_tree(const TreeNode *p, const TreeNode *q) {
    if (!p || !q) return p == q;
    return p->val == q->val && is_same_tree(p->left, q->left) && is_same_tree(p->right, q->right);
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all pairs; only the widest level waits at the same time.
//// test
static bool same_and_free(TreeNode *p, TreeNode *q) {
    bool same = is_same_tree(p, q);
    tree_free(p);
    tree_free(q);
    return same;
}

TEST(same) {
    CHECK(same_and_free(TREE(1, 2, 3), TREE(1, 2, 3)));
}

TEST(different_shape) {
    CHECK(!same_and_free(TREE(1, 2), TREE(1, NIL, 2)));
}

TEST(different_values) {
    CHECK(!same_and_free(TREE(1, 2, 1), TREE(1, 1, 2)));
}
