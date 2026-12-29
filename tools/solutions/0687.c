//// h
/* Returns the number of edges on the longest path whose nodes all have the same value; it may bend at one node. */
int longest_univalue_path(const TreeNode *root);
//// v1
/* Nodes on the longest way down from here with only this value. */
static int arm(const TreeNode *node, int value) {
    if (!node || node->val != value) return 0;
    return 1 + imax(arm(node->left, value), arm(node->right, value));
}

int longest_univalue_path(const TreeNode *root) {
    if (!root) return 0;
    int here = arm(root->left, root->val) + arm(root->right, root->val);
    return imax(here, imax(longest_univalue_path(root->left), longest_univalue_path(root->right)));
}
//// v2
/* Returns the edges on the longest way down with the value of this node. */
static int arm(const TreeNode *node, int *best) {
    if (!node) return 0;
    int l = arm(node->left, best), r = arm(node->right, best);
    l = node->left && node->left->val == node->val ? l + 1 : 0;
    r = node->right && node->right->val == node->val ? r + 1 : 0;
    *best = imax(*best, l + r);
    return imax(l, r);
}

int longest_univalue_path(const TreeNode *root) {
    int best = 0;
    arm(root, &best);
    return best;
}
//// test
static int path_and_free(TreeNode *root) {
    int result = longest_univalue_path(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, path_and_free(TREE(5, 4, 5, 1, 1, NIL, 5)));
    CHECK_INT(2, path_and_free(TREE(1, 4, 5, 4, 4, NIL, 5)));
    CHECK_INT(0, path_and_free(NULL));
    CHECK_INT(4, path_and_free(TREE(1, 1, 1, 1, 1, 1)));
}
