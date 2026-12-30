//// h
/* Returns the lowest node of the search tree that has both p and q in its subtree; a node is in its own subtree. */
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q);
//// v1
/* Writes the nodes from the root to the target and returns their number. */
static int path_to(TreeNode *node, int target, TreeNode **path) {
    int len = 0;
    path[len++] = node;
    while (node->val != target) {
        node = target < node->val ? node->left : node->right;
        path[len++] = node;
    }
    return len;
}

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    size_t nodes = (size_t)tree_size(root);
    TreeNode **a = xmalloc(nodes * sizeof *a), **b = xmalloc(nodes * sizeof *b);
    int shared = imin(path_to(root, p->val, a), path_to(root, q->val, b)), i = 0;
    while (i + 1 < shared && a[i + 1] == b[i + 1]) i++;
    TreeNode *result = a[i];
    free(a);
    free(b);
    return result;
}
//// v2
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    TreeNode *n = root;
    while (true) {
        if (p->val < n->val && q->val < n->val) n = n->left;
        else if (p->val > n->val && q->val > n->val) n = n->right;
        else return n;
    }
}
//// test
TEST(examples) {
    TreeNode *root = TREE(6, 2, 8, 0, 4, 7, 9, NIL, NIL, 3, 5);
    CHECK_INT(6, lowest_common_ancestor(root, tree_find(root, 2), tree_find(root, 8))->val);
    CHECK_INT(2, lowest_common_ancestor(root, tree_find(root, 2), tree_find(root, 4))->val);
    CHECK_INT(4, lowest_common_ancestor(root, tree_find(root, 3), tree_find(root, 5))->val);
    tree_free(root);
}
