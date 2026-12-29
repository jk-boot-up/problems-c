//// h
/* Returns the node of the search tree with this value, or NULL. */
TreeNode *search_bst(TreeNode *root, int val);
//// v1
TreeNode *search_bst(TreeNode *root, int val) {
    if (!root || root->val == val) return root;
    return search_bst(val < root->val ? root->left : root->right, val);
}
//// v2
TreeNode *search_bst(TreeNode *root, int val) {
    TreeNode *n = root;
    while (n && n->val != val) n = val < n->val ? n->left : n->right;
    return n;
}
//// test
TEST(examples) {
    TreeNode *root = TREE(4, 2, 7, 1, 3);
    CHECK(search_bst(root, 2) == root->left);
    CHECK(search_bst(root, 3) == root->left->right);
    CHECK(search_bst(root, 5) == NULL);
    tree_free(root);
}
