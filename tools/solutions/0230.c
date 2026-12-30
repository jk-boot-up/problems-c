//// h
/* Returns the k-th smallest value (k = 1 is the smallest) of a binary search tree with at least k nodes. */
int kth_smallest(const TreeNode *root, int k);
//// v1
static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

int kth_smallest(const TreeNode *root, int k) {
    Vec values = {0};
    inorder(root, &values);
    int kth = values.data[k - 1];
    vec_free(&values);
    return kth;
}
//// v2
static int height(const TreeNode *n) { return n ? 1 + imax(height(n->left), height(n->right)) : 0; }

int kth_smallest(const TreeNode *root, int k) {
    const TreeNode **stack = xmalloc((size_t)height(root) * sizeof *stack), *n = root;
    int top = 0;
    while (true) {
        for (; n; n = n->left) stack[top++] = n;
        n = stack[--top];
        if (--k == 0) break;
        n = n->right;
    }
    free(stack);
    return n->val;
}
//// test
static int kth_and_free(TreeNode *root, int k) {
    int kth = kth_smallest(root, k);
    tree_free(root);
    return kth;
}

TEST(first) {
    CHECK_INT(1, kth_and_free(TREE(3, 1, 4, NIL, 2), 1));
}

TEST(third) {
    CHECK_INT(3, kth_and_free(TREE(5, 3, 6, 2, 4, NIL, NIL, 1), 3));
}

TEST(largest) {
    CHECK_INT(6, kth_and_free(TREE(5, 3, 6, 2, 4, NIL, NIL, 1), 6));
}
