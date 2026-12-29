//// h
/* Builds the tree with the given traversals of n distinct values. The caller frees it. */
TreeNode *build_tree(const int *inorder, const int *postorder, int n);
//// v1
TreeNode *build_tree(const int *inorder, const int *postorder, int n) {
    if (n == 0) return NULL;
    int root = postorder[n - 1], i = 0;
    while (inorder[i] != root) i++;
    /* The parts are not copied: a part is a pointer to its beginning and a length. */
    TreeNode *left = build_tree(inorder, postorder, i);
    TreeNode *right = build_tree(inorder + i + 1, postorder + i, n - 1 - i);
    return tree_node(root, left, right);
}
//// v2
/* Builds the subtree of inorder positions lo..hi; *next is the position of its root in postorder. */
static TreeNode *build(const int *postorder, const HashMap *inorder_index, int *next, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *root = tree_node(postorder[(*next)--], NULL, NULL);
    int m = (int)map_get(inorder_index, root->val, -1);
    root->right = build(postorder, inorder_index, next, m + 1, hi);
    root->left = build(postorder, inorder_index, next, lo, m - 1);
    return root;
}

TreeNode *build_tree(const int *inorder, const int *postorder, int n) {
    HashMap inorder_index = {0};
    for (int i = 0; i < n; i++) map_put(&inorder_index, inorder[i], i);
    int next = n - 1;
    TreeNode *root = build(postorder, &inorder_index, &next, 0, n - 1);
    map_free(&inorder_index);
    return root;
}
//// sub
Find the root in the inorder array and build both sides from copies. => Find the root in the inorder array and build both sides from their parts.
where to cut the postorder array. => where to cut the postorder array. In C, a part is only a pointer and a length, so nothing is copied.
a search and copies for each node of a chain => a search for each node of a chain
O(n²)** — the copies on all levels of a chain. => O(n²)** — if the parts were copied on all levels of a chain; with pointers, only the recursion depth, O(h).
//// test
TEST(example1) {
    CHECK_TREE("[3,9,20,null,null,15,7]", build_tree((int[]){9, 3, 15, 20, 7}, (int[]){9, 15, 7, 20, 3}, 5));
}

TEST(single) {
    CHECK_TREE("[-1]", build_tree((int[]){-1}, (int[]){-1}, 1));
}

TEST(right_chain) {
    CHECK_TREE("[1,null,2,null,3]", build_tree((int[]){1, 2, 3}, (int[]){3, 2, 1}, 3));
}
