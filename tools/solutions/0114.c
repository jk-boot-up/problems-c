//// h
/* Turns the tree into a list in preorder, linked by the right pointers; every left pointer becomes NULL. */
void flatten(TreeNode *root);
//// v1
static int preorder(TreeNode *n, TreeNode **out, int k) {
    if (!n) return k;
    out[k++] = n;
    k = preorder(n->left, out, k);
    return preorder(n->right, out, k);
}

void flatten(TreeNode *root) {
    if (!root) return;
    TreeNode **order = xmalloc((size_t)tree_size(root) * sizeof *order);
    int n = preorder(root, order, 0);
    for (int i = 0; i < n; i++) {
        order[i]->left = NULL;
        order[i]->right = i + 1 < n ? order[i + 1] : NULL;
    }
    free(order);
}
//// v2
void flatten(TreeNode *root) {
    for (TreeNode *cur = root; cur; cur = cur->right) {
        if (cur->left) {
            TreeNode *rightmost = cur->left;
            while (rightmost->right) rightmost = rightmost->right;
            rightmost->right = cur->right;
            cur->right = cur->left;
            cur->left = NULL;
        }
    }
}
//// test
TEST(example) {
    TreeNode *root = TREE(1, 2, 5, 3, 4, NIL, 6);
    flatten(root);
    CHECK_TREE("[1,null,2,null,3,null,4,null,5,null,6]", root);
}

TEST(empty) {
    flatten(NULL);
}

TEST(left_only) {
    TreeNode *root = TREE(1, 2);
    flatten(root);
    CHECK_TREE("[1,null,2]", root);
}
