//// h
/* Returns the values in the order left subtree, node, right subtree. The caller frees them. */
Vec inorder_traversal(const TreeNode *root);
//// v1
static void walk(const TreeNode *n, Vec *out) {
    if (!n) return;
    walk(n->left, out);
    vec_push(out, n->val);
    walk(n->right, out);
}

Vec inorder_traversal(const TreeNode *root) {
    Vec out = {0};
    walk(root, &out);
    return out;
}
//// v2
Vec inorder_traversal(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack), *cur = root;
    int size = 0;
    while (cur || size > 0) {
        while (cur) {
            stack[size++] = cur;
            cur = cur->left;
        }
        cur = stack[--size];
        vec_push(&out, cur->val);
        cur = cur->right;
    }
    free(stack);
    return out;
}
//// test
TEST(examples) {
    TreeNode *a = TREE(1, NIL, 2, 3), *b = TREE(1, 2, 3, 4, 5);
    CHECK_VEC("[1,3,2]", inorder_traversal(a));
    CHECK_VEC("[4,2,5,1,3]", inorder_traversal(b));
    CHECK_VEC("[]", inorder_traversal(NULL));
    tree_free(a);
    tree_free(b);
}
