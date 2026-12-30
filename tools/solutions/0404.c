//// h
/* Returns the sum of all leaves that are the left child of their parent. */
int sum_of_left_leaves(const TreeNode *root);
//// v1
static int dfs(const TreeNode *node, bool is_left) {
    if (!node) return 0;
    if (!node->left && !node->right) return is_left ? node->val : 0;
    return dfs(node->left, true) + dfs(node->right, false);
}

int sum_of_left_leaves(const TreeNode *root) {
    return dfs(root, false);
}
//// v2
int sum_of_left_leaves(const TreeNode *root) {
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0, sum = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *node = stack[--size], *left = node->left;
        if (left && !left->left && !left->right) sum += left->val;
        if (node->right) stack[size++] = node->right;
        if (left) stack[size++] = left;
    }
    free(stack);
    return sum;
}
//// sub
the stack holds at most one waiting node per level, up to `n`. => at most one waiting node per level, up to `n`; for simplicity the array has room for all nodes.
//// test
static int sum_and_free(TreeNode *root) {
    int result = sum_of_left_leaves(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(24, sum_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_INT(0, sum_and_free(TREE(1)));
    CHECK_INT(4, sum_and_free(TREE(1, 2, 3, 4, 5)));
    CHECK_INT(0, sum_and_free(TREE(1, NIL, 2)));
}
