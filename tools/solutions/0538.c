//// h
/* Adds to each value of the search tree the sum of all larger values. Changes the tree itself and returns its root. */
TreeNode *convert_bst(TreeNode *root);
//// v1
static void collect(TreeNode *node, TreeNode **nodes, int *size) {
    if (!node) return;
    collect(node->left, nodes, size);
    nodes[(*size)++] = node;
    collect(node->right, nodes, size);
}

TreeNode *convert_bst(TreeNode *root) {
    if (!root) return NULL;
    TreeNode **nodes = xmalloc((size_t)tree_size(root) * sizeof *nodes);
    int size = 0;
    collect(root, nodes, &size);
    for (int i = size - 2; i >= 0; i--) nodes[i]->val += nodes[i + 1]->val;
    free(nodes);
    return root;
}
//// v2
static void walk(TreeNode *node, int *sum) {
    if (!node) return;
    walk(node->right, sum);
    *sum += node->val;
    node->val = *sum;
    walk(node->left, sum);
}

TreeNode *convert_bst(TreeNode *root) {
    int sum = 0;
    walk(root, &sum);
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[30,36,21,36,35,26,15,null,null,null,33,null,null,null,8]",
               convert_bst(TREE(4, 1, 6, 0, 2, 5, 7, NIL, NIL, NIL, 3, NIL, NIL, NIL, 8)));
    CHECK_TREE("[1,null,1]", convert_bst(TREE(0, NIL, 1)));
    CHECK(convert_bst(NULL) == NULL);
}
