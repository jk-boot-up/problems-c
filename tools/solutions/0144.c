//// h
/* Returns the values in the order node, left subtree, right subtree. The caller frees them. */
Vec preorder_traversal(const TreeNode *root);
//// v1
static void visit(const TreeNode *node, Vec *out) {
    if (!node) return;
    vec_push(out, node->val);
    visit(node->left, out);
    visit(node->right, out);
}

Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    visit(root, &out);
    return out;
}
//// v2
Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *n = stack[--size];
        vec_push(&out, n->val);
        if (n->right) stack[size++] = n->right;
        if (n->left) stack[size++] = n->left;
    }
    free(stack);
    return out;
}
//// v3
Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    TreeNode *node = (TreeNode *)root; /* some links change for a while, but all of them are restored */
    while (node) {
        if (!node->left) {
            vec_push(&out, node->val);
            node = node->right;
            continue;
        }
        TreeNode *last = node->left; /* the last node of the left side */
        while (last->right && last->right != node) last = last->right;
        if (!last->right) {
            vec_push(&out, node->val);
            last->right = node; /* the way back */
            node = node->left;
        } else {
            last->right = NULL;
            node = node->right;
        }
    }
    return out;
}
//// test
TEST(examples) {
    TreeNode *a = TREE(1, NIL, 2, 3), *b = TREE(1, 2, 3, 4, 5);
    CHECK_VEC("[1,2,3]", preorder_traversal(a));
    CHECK_VEC("[1,2,4,5,3]", preorder_traversal(b));
    CHECK_VEC("[]", preorder_traversal(NULL));
    tree_free(a);
    tree_free(b);
}
