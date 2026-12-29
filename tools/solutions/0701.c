//// h
/* Adds a new value to the search tree as a leaf and returns the root. */
TreeNode *insert_into_bst(TreeNode *root, int val);
//// v1
TreeNode *insert_into_bst(TreeNode *root, int val) {
    if (!root) return tree_node(val, NULL, NULL);
    if (val < root->val) root->left = insert_into_bst(root->left, val);
    else root->right = insert_into_bst(root->right, val);
    return root;
}
//// v2
TreeNode *insert_into_bst(TreeNode *root, int val) {
    TreeNode **link = &root; /* the pointer that will lead to the new node */
    while (*link) link = val < (*link)->val ? &(*link)->left : &(*link)->right;
    *link = tree_node(val, NULL, NULL);
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[4,2,7,1,3,5]", insert_into_bst(TREE(4, 2, 7, 1, 3), 5));
    CHECK_TREE("[5]", insert_into_bst(NULL, 5));
}
