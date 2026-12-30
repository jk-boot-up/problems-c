//// h
/* Returns the values in the order left subtree, right subtree, node. The caller frees them. */
Vec postorder_traversal(const TreeNode *root);
//// v1
static void visit(const TreeNode *node, Vec *out) {
    if (!node) return;
    visit(node->left, out);
    visit(node->right, out);
    vec_push(out, node->val);
}

Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    visit(root, &out);
    return out;
}
//// v2
Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) { /* visits node, right, left */
        const TreeNode *n = stack[--size];
        vec_push(&out, n->val);
        if (n->left) stack[size++] = n->left;
        if (n->right) stack[size++] = n->right;
    }
    free(stack);
    for (int l = 0, r = out.len - 1; l < r; l++, r--) swap_int(&out.data[l], &out.data[r]);
    return out;
}
//// v3
Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack), *node = root, *last = NULL;
    int size = 0;
    while (node || size > 0) {
        for (; node; node = node->left) stack[size++] = node;
        const TreeNode *top = stack[size - 1];
        if (top->right && top->right != last) { /* the right side comes first */
            node = top->right;
            continue;
        }
        last = stack[--size];
        vec_push(&out, last->val);
    }
    free(stack);
    return out;
}
//// test
TEST(examples) {
    TreeNode *a = TREE(1, NIL, 2, 3), *b = TREE(1, 2, 3, 4, 5);
    CHECK_VEC("[3,2,1]", postorder_traversal(a));
    CHECK_VEC("[4,5,2,3,1]", postorder_traversal(b));
    CHECK_VEC("[]", postorder_traversal(NULL));
    tree_free(a);
    tree_free(b);
}
