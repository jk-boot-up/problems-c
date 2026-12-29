//// h
/* Returns the smallest difference between two values of a binary search tree with at least two nodes. */
int get_minimum_difference(const TreeNode *root);
//// v1
static void collect(const TreeNode *n, Vec *values) {
    if (!n) return;
    vec_push(values, n->val);
    collect(n->left, values);
    collect(n->right, values);
}

int get_minimum_difference(const TreeNode *root) {
    Vec values = {0};
    collect(root, &values);
    int best = INT_MAX;
    for (int i = 0; i < values.len; i++) {
        for (int j = i + 1; j < values.len; j++) best = imin(best, abs(values.data[i] - values.data[j]));
    }
    vec_free(&values);
    return best;
}
//// v2
static void inorder(const TreeNode *n, const TreeNode **prev, int *best) {
    if (!n) return;
    inorder(n->left, prev, best);
    if (*prev) *best = imin(*best, n->val - (*prev)->val);
    *prev = n;
    inorder(n->right, prev, best);
}

int get_minimum_difference(const TreeNode *root) {
    const TreeNode *prev = NULL;
    int best = INT_MAX;
    inorder(root, &prev, &best);
    return best;
}
//// test
static int difference_and_free(TreeNode *root) {
    int difference = get_minimum_difference(root);
    tree_free(root);
    return difference;
}

TEST(example1) {
    CHECK_INT(1, difference_and_free(TREE(4, 2, 6, 1, 3)));
}

TEST(example2) {
    CHECK_INT(1, difference_and_free(TREE(1, 0, 48, NIL, NIL, 12, 49)));
}

TEST(two_nodes) {
    CHECK_INT(7, difference_and_free(TREE(10, 3)));
}
