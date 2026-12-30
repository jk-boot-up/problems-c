//// h
/* Builds the binary search tree with this preorder (different values, n >= 1). The caller frees it. */
TreeNode *bst_from_preorder(const int *preorder, int n);
//// v1
TreeNode *bst_from_preorder(const int *preorder, int n) {
    TreeNode *root = NULL;
    for (int i = 0; i < n; i++) {
        TreeNode **link = &root; /* go to the free place */
        while (*link) link = preorder[i] < (*link)->val ? &(*link)->left : &(*link)->right;
        *link = tree_node(preorder[i], NULL, NULL);
    }
    return root;
}
//// v2
TreeNode *bst_from_preorder(const int *preorder, int n) {
    TreeNode **stack = xmalloc((size_t)n * sizeof *stack), *root = tree_node(preorder[0], NULL, NULL);
    int size = 0;
    stack[size++] = root;
    for (int i = 1; i < n; i++) {
        TreeNode *node = tree_node(preorder[i], NULL, NULL), *parent = NULL;
        while (size > 0 && stack[size - 1]->val < node->val) parent = stack[--size];
        if (parent) parent->right = node;
        else stack[size - 1]->left = node;
        stack[size++] = node;
    }
    free(stack);
    return root;
}
//// v3
/* Builds the subtree of all next values up to bound; *values moves on to the first unused one. */
static TreeNode *build(const int **values, const int *end, int bound) {
    if (*values == end || **values > bound) return NULL;
    TreeNode *node = tree_node(*(*values)++, NULL, NULL);
    node->left = build(values, end, node->val);
    node->right = build(values, end, bound);
    return node;
}

TreeNode *bst_from_preorder(const int *preorder, int n) {
    return build(&preorder, preorder + n, INT_MAX);
}
//// test
TEST(examples) {
    CHECK_TREE("[8,5,10,1,7,null,12]", bst_from_preorder(INTS(8, 5, 1, 7, 10, 12)));
    CHECK_TREE("[1,null,3]", bst_from_preorder(INTS(1, 3)));
    CHECK_TREE("[3,2,null,1]", bst_from_preorder(INTS(3, 2, 1)));
}
