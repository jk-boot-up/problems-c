//// h
/* Returns the number of nodes of a complete binary tree. */
int count_nodes(const TreeNode *root);
//// v1
int count_nodes(const TreeNode *root) {
    return root ? 1 + count_nodes(root->left) + count_nodes(root->right) : 0;
}
//// v2
int count_nodes(const TreeNode *root) {
    if (!root) return 0;
    int left = 0, right = 0;
    for (const TreeNode *n = root; n; n = n->left) left++;
    for (const TreeNode *n = root; n; n = n->right) right++;
    if (left == right) return (1 << left) - 1; /* a perfect tree */
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}
//// test
static int count_and_free(TreeNode *root) {
    int count = count_nodes(root);
    tree_free(root);
    return count;
}

TEST(last_level_partial) {
    CHECK_INT(6, count_and_free(TREE(1, 2, 3, 4, 5, 6)));
}

TEST(perfect) {
    CHECK_INT(7, count_and_free(TREE(1, 2, 3, 4, 5, 6, 7)));
}

TEST(empty) {
    CHECK_INT(0, count_nodes(NULL));
}
