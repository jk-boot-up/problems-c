//// h
/*
 * Lays the trees on top of each other and adds the values of nodes at the same place. Takes over both trees: the result
 * consists of their nodes, and the ones no longer needed are released.
 */
TreeNode *merge_trees(TreeNode *root1, TreeNode *root2);
//// v1
TreeNode *merge_trees(TreeNode *root1, TreeNode *root2) {
    if (!root1) return root2;
    if (!root2) return root1;
    root1->val += root2->val;
    root1->left = merge_trees(root1->left, root2->left);
    root1->right = merge_trees(root1->right, root2->right);
    free(root2); /* its children have a new parent */
    return root1;
}
//// v2
typedef struct {
    TreeNode *a, *b;
} Pair;

TreeNode *merge_trees(TreeNode *root1, TreeNode *root2) {
    if (!root1) return root2;
    if (!root2) return root1;
    Pair *stack = xmalloc((size_t)tree_size(root1) * sizeof *stack);
    int size = 0;
    stack[size++] = (Pair){root1, root2};
    while (size > 0) {
        TreeNode *a = stack[--size].a, *b = stack[size].b;
        a->val += b->val;
        if (!a->right) a->right = b->right;
        else if (b->right) stack[size++] = (Pair){a->right, b->right};
        if (!a->left) a->left = b->left;
        else if (b->left) stack[size++] = (Pair){a->left, b->left};
        free(b); /* its children have a new parent or wait on the stack */
    }
    free(stack);
    return root1;
}
//// test
TEST(examples) {
    CHECK_TREE("[3,4,5,5,4,null,7]", merge_trees(TREE(1, 3, 2, 5), TREE(2, 1, 3, NIL, 4, NIL, 7)));
    CHECK_TREE("[2,2]", merge_trees(TREE(1), TREE(1, 2)));
}
