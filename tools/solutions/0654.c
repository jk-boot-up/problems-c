//// h
/*
 * The largest number becomes the root; the numbers before and behind it form its subtrees in the same way. All numbers are
 * different. The caller frees the tree.
 */
TreeNode *construct_maximum_binary_tree(const int *nums, int n);
//// v1
TreeNode *construct_maximum_binary_tree(const int *nums, int n) {
    if (n == 0) return NULL;
    int top = 0;
    for (int i = 1; i < n; i++) {
        if (nums[i] > nums[top]) top = i;
    }
    TreeNode *left = construct_maximum_binary_tree(nums, top);
    TreeNode *right = construct_maximum_binary_tree(nums + top + 1, n - top - 1);
    return tree_node(nums[top], left, right);
}
//// v2
TreeNode *construct_maximum_binary_tree(const int *nums, int n) {
    if (n == 0) return NULL;
    TreeNode **stack = xmalloc((size_t)n * sizeof *stack); /* values fall from bottom to top */
    int size = 0;
    for (int i = 0; i < n; i++) {
        TreeNode *node = tree_node(nums[i], NULL, NULL);
        while (size > 0 && stack[size - 1]->val < nums[i]) node->left = stack[--size];
        if (size > 0) stack[size - 1]->right = node;
        stack[size++] = node;
    }
    TreeNode *root = stack[0];
    free(stack);
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[6,3,5,null,2,0,null,null,1]", construct_maximum_binary_tree(INTS(3, 2, 1, 6, 0, 5)));
    CHECK_TREE("[3,null,2,null,1]", construct_maximum_binary_tree(INTS(3, 2, 1)));
}
