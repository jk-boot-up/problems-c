//// h
/* Returns the smallest difference between two values of a binary search tree with at least two nodes. */
int min_diff_in_bst(const TreeNode *root);
//// v1
static void collect(const TreeNode *node, Vec *values) {
    if (!node) return;
    collect(node->left, values);
    vec_push(values, node->val);
    collect(node->right, values);
}

int min_diff_in_bst(const TreeNode *root) {
    Vec values = {0};
    collect(root, &values);
    int best = INT_MAX;
    for (int i = 1; i < values.len; i++) best = imin(best, values.data[i] - values.data[i - 1]);
    vec_free(&values);
    return best;
}
//// v2
int min_diff_in_bst(const TreeNode *root) {
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack), *cur = root, *prev = NULL;
    int size = 0, best = INT_MAX;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        if (prev) best = imin(best, cur->val - prev->val);
        prev = cur;
        cur = cur->right;
    }
    free(stack);
    return best;
}
//// test
static int difference(TreeNode *root) {
    int result = min_diff_in_bst(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(1, difference(TREE(4, 2, 6, 1, 3)));
    CHECK_INT(1, difference(TREE(1, 0, 48, NIL, NIL, 12, 49)));
    CHECK_INT(1, difference(TREE(90, 69, NIL, 49, 89, NIL, 52)));
}
