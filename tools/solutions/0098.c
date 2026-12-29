//// h
/* Returns whether every left subtree holds only smaller and every right subtree only larger values. */
bool is_valid_bst(const TreeNode *root);
//// v1
static bool inorder(const TreeNode *n, const TreeNode **prev) {
    if (!n) return true;
    if (!inorder(n->left, prev)) return false;
    if (*prev && n->val <= (*prev)->val) return false;
    *prev = n;
    return inorder(n->right, prev);
}

bool is_valid_bst(const TreeNode *root) {
    const TreeNode *prev = NULL;
    return inorder(root, &prev);
}
//// v2
static bool valid(const TreeNode *n, long long low, long long high) {
    if (!n) return true;
    if (n->val <= low || n->val >= high) return false;
    return valid(n->left, low, n->val) && valid(n->right, n->val, high);
}

bool is_valid_bst(const TreeNode *root) {
    return valid(root, LLONG_MIN, LLONG_MAX);
}
//// test
static bool valid_and_free(TreeNode *root) {
    bool valid = is_valid_bst(root);
    tree_free(root);
    return valid;
}

TEST(valid) {
    CHECK(valid_and_free(TREE(2, 1, 3)));
}

TEST(deep_violation) {
    CHECK(!valid_and_free(TREE(5, 1, 4, NIL, NIL, 3, 6)));
    CHECK(!valid_and_free(TREE(5, 4, 6, NIL, NIL, 3, 7)));
}

TEST(duplicates_and_extremes) {
    CHECK(!valid_and_free(TREE(2, 2, 2)));
    CHECK(valid_and_free(TREE(2147483647)));
}
