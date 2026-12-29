//// h
/*
 * Removes all values outside of low to high from the search tree and returns its new root. The removed nodes are released.
 */
TreeNode *trim_bst(TreeNode *root, int low, int high);
//// v1
TreeNode *trim_bst(TreeNode *root, int low, int high) {
    if (!root) return NULL;
    if (root->val < low || root->val > high) { /* only one side can hold values to keep */
        TreeNode **side = root->val < low ? &root->right : &root->left, *kept = *side;
        *side = NULL;
        tree_free(root);
        return trim_bst(kept, low, high);
    }
    root->left = trim_bst(root->left, low, high);
    root->right = trim_bst(root->right, low, high);
    return root;
}
//// v2
/* Releases the node and its left side; returns its right side. */
static TreeNode *keep_right(TreeNode *node) {
    TreeNode *kept = node->right;
    node->right = NULL;
    tree_free(node);
    return kept;
}

/* Releases the node and its right side; returns its left side. */
static TreeNode *keep_left(TreeNode *node) {
    TreeNode *kept = node->left;
    node->left = NULL;
    tree_free(node);
    return kept;
}

TreeNode *trim_bst(TreeNode *root, int low, int high) {
    while (root && (root->val < low || root->val > high)) root = root->val < low ? keep_right(root) : keep_left(root);
    for (TreeNode *node = root; node; node = node->left) {
        while (node->left && node->left->val < low) node->left = keep_right(node->left);
    }
    for (TreeNode *node = root; node; node = node->right) {
        while (node->right && node->right->val > high) node->right = keep_left(node->right);
    }
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[1,null,2]", trim_bst(TREE(1, 0, 2), 1, 2));
    CHECK_TREE("[3,2,null,1]", trim_bst(TREE(3, 0, 4, NIL, 2, NIL, NIL, 1), 1, 3));
}
