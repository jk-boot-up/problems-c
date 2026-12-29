//// h
/* Returns whether the heights of the two subtrees differ by at most 1 at every node. */
bool is_balanced(const TreeNode *root);
//// v1
static int height(const TreeNode *node) {
    return node ? 1 + imax(height(node->left), height(node->right)) : 0;
}

bool is_balanced(const TreeNode *root) {
    if (!root) return true;
    if (abs(height(root->left) - height(root->right)) > 1) return false;
    return is_balanced(root->left) && is_balanced(root->right);
}
//// v2
/* Height of the tree, or -1 if it is not balanced. */
static int height(const TreeNode *n) {
    if (!n) return 0;
    int l = height(n->left);
    if (l < 0) return -1;
    int r = height(n->right);
    if (r < 0 || abs(l - r) > 1) return -1;
    return 1 + imax(l, r);
}

bool is_balanced(const TreeNode *root) {
    return height(root) >= 0;
}
//// test
TEST(examples) {
    TreeNode *a = TREE(3, 9, 20, NIL, NIL, 15, 7), *b = TREE(1, 2, 2, 3, 3, NIL, NIL, 4, 4);
    CHECK(is_balanced(a));
    CHECK(!is_balanced(b));
    CHECK(is_balanced(NULL));
    tree_free(a);
    tree_free(b);
}
