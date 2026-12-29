//// h
/* Returns the number of edges on the longest path between two nodes. */
int diameter_of_binary_tree(const TreeNode *root);
//// v1
static int height(const TreeNode *node) {
    return node ? 1 + imax(height(node->left), height(node->right)) : 0;
}

int diameter_of_binary_tree(const TreeNode *root) {
    if (!root) return 0;
    int through = height(root->left) + height(root->right);
    return imax(through, imax(diameter_of_binary_tree(root->left), diameter_of_binary_tree(root->right)));
}
//// v2
static int height(const TreeNode *n, int *best) {
    if (!n) return 0;
    int l = height(n->left, best), r = height(n->right, best);
    *best = imax(*best, l + r);
    return 1 + imax(l, r);
}

int diameter_of_binary_tree(const TreeNode *root) {
    int best = 0;
    height(root, &best);
    return best;
}
//// test
static int diameter(TreeNode *root) {
    int result = diameter_of_binary_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, diameter(TREE(1, 2, 3, 4, 5)));
    CHECK_INT(1, diameter(TREE(1, 2)));
}

TEST(not_through_root) {
    CHECK_INT(4, diameter(TREE(1, 2, NIL, 3, 4, 5, NIL, NIL, 6)));
}
