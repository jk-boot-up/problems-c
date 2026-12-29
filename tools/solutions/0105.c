//// h
/* Builds the tree with the given traversals of n distinct values. The caller frees it. */
TreeNode *build_tree(const int *preorder, const int *inorder, int n);
//// v1
/* Builds the subtree of inorder[lo..hi]; *next is the position of its root in preorder. */
static TreeNode *build(const int *preorder, const int *inorder, int *next, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *root = tree_node(preorder[(*next)++], NULL, NULL);
    int m = lo;
    while (inorder[m] != root->val) m++;
    root->left = build(preorder, inorder, next, lo, m - 1);
    root->right = build(preorder, inorder, next, m + 1, hi);
    return root;
}

TreeNode *build_tree(const int *preorder, const int *inorder, int n) {
    int next = 0;
    return build(preorder, inorder, &next, 0, n - 1);
}
//// v2
/* Builds the subtree of inorder positions lo..hi; *next is the position of its root in preorder. */
static TreeNode *build(const int *preorder, const HashMap *inorder_index, int *next, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *root = tree_node(preorder[(*next)++], NULL, NULL);
    int m = (int)map_get(inorder_index, root->val, -1);
    root->left = build(preorder, inorder_index, next, lo, m - 1);
    root->right = build(preorder, inorder_index, next, m + 1, hi);
    return root;
}

TreeNode *build_tree(const int *preorder, const int *inorder, int n) {
    HashMap inorder_index = {0};
    for (int i = 0; i < n; i++) map_put(&inorder_index, inorder[i], i);
    int next = 0;
    TreeNode *root = build(preorder, &inorder_index, &next, 0, n - 1);
    map_free(&inorder_index);
    return root;
}
//// test
TEST(example1) {
    CHECK_TREE("[3,9,20,null,null,15,7]", build_tree((int[]){3, 9, 20, 15, 7}, (int[]){9, 3, 15, 20, 7}, 5));
}

TEST(single) {
    CHECK_TREE("[-1]", build_tree((int[]){-1}, (int[]){-1}, 1));
}

TEST(left_chain) {
    CHECK_TREE("[3,2,null,1]", build_tree((int[]){3, 2, 1}, (int[]){1, 2, 3}, 3));
}
