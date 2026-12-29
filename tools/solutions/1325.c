//// h
/*
 * Removes leaves with the value target until there are none left; a node that becomes a leaf counts, too. Releases the
 * removed nodes and returns the root, or NULL if nothing remains.
 */
TreeNode *remove_leaf_nodes(TreeNode *root, int target);
//// v1
static TreeNode *pass(TreeNode *node, int target, bool *changed) {
    if (!node) return NULL;
    if (!node->left && !node->right && node->val == target) {
        *changed = true;
        free(node);
        return NULL;
    }
    node->left = pass(node->left, target, changed);
    node->right = pass(node->right, target, changed);
    return node;
}

TreeNode *remove_leaf_nodes(TreeNode *root, int target) {
    bool changed;
    do {
        changed = false;
        root = pass(root, target, &changed);
    } while (changed);
    return root;
}
//// v2
TreeNode *remove_leaf_nodes(TreeNode *root, int target) {
    if (!root) return NULL;
    root->left = remove_leaf_nodes(root->left, target);
    root->right = remove_leaf_nodes(root->right, target);
    if (root->left || root->right || root->val != target) return root;
    free(root);
    return NULL;
}
//// sub
children left and its value is `target`, return `NULL`. => children left and its value is `target`, release it and return `NULL`.
//// test
TEST(examples) {
    CHECK_TREE("[1,null,3,null,4]", remove_leaf_nodes(TREE(1, 2, 3, 2, NIL, 2, 4), 2));
    CHECK_TREE("[1,3,null,null,2]", remove_leaf_nodes(TREE(1, 3, 3, 3, 2), 3));
    CHECK_TREE("[1]", remove_leaf_nodes(TREE(1, 2, NIL, 2, NIL, 2), 2));
    CHECK(remove_leaf_nodes(TREE(1, 1, 1), 1) == NULL);
}
