//// h
/*
 * All values are 0 or 1. Removes and frees every subtree without a 1. Returns the root, or NULL if nothing is left. The
 * caller frees the tree.
 */
TreeNode *prune_tree(TreeNode *root);
//// v1
static bool contains_one(const TreeNode *t) {
    return t && (t->val == 1 || contains_one(t->left) || contains_one(t->right));
}

TreeNode *prune_tree(TreeNode *root) {
    if (!contains_one(root)) {
        tree_free(root);
        return NULL;
    }
    root->left = prune_tree(root->left);
    root->right = prune_tree(root->right);
    return root;
}
//// v2
TreeNode *prune_tree(TreeNode *root) {
    if (!root) return NULL;
    root->left = prune_tree(root->left);
    root->right = prune_tree(root->right);
    if (root->val == 1 || root->left || root->right) return root;
    free(root);
    return NULL;
}
//// test
TEST(examples) {
    CHECK_TREE("[1,null,0,null,1]", prune_tree(TREE(1, NIL, 0, 0, 1)));
    CHECK_TREE("[1,null,1,null,1]", prune_tree(TREE(1, 0, 1, 0, 0, 0, 1)));
    CHECK_TREE("[1,1,0,1,1,null,1]", prune_tree(TREE(1, 1, 0, 1, 1, 0, 1, 0)));
    CHECK(prune_tree(TREE(0, 0, 0)) == NULL);
}
