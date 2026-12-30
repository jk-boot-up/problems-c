//// h
/* Returns the values of both search trees in ascending order. */
Vec get_all_elements(const TreeNode *root1, const TreeNode *root2);
//// v1
static void collect(const TreeNode *node, Vec *all) {
    if (!node) return;
    vec_push(all, node->val);
    collect(node->left, all);
    collect(node->right, all);
}

Vec get_all_elements(const TreeNode *root1, const TreeNode *root2) {
    Vec all = {0};
    collect(root1, &all);
    collect(root2, &all);
    sort_ints(all.data, all.len);
    return all;
}
//// v2
static Vec inorder(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack), *cur = root;
    int size = 0;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        vec_push(&out, cur->val);
        cur = cur->right;
    }
    free(stack);
    return out;
}

Vec get_all_elements(const TreeNode *root1, const TreeNode *root2) {
    Vec a = inorder(root1), b = inorder(root2), out = {0};
    int i = 0, j = 0;
    while (i < a.len || j < b.len) {
        if (j == b.len || (i < a.len && a.data[i] <= b.data[j])) vec_push(&out, a.data[i++]);
        else vec_push(&out, b.data[j++]);
    }
    vec_free(&a);
    vec_free(&b);
    return out;
}
//// sub
let the library sort it. => let `qsort` sort it.
//// test
static Vec all(TreeNode *a, TreeNode *b) {
    Vec out = get_all_elements(a, b);
    tree_free(a);
    tree_free(b);
    return out;
}

TEST(examples) {
    CHECK_VEC("[0,1,1,2,3,4]", all(TREE(2, 1, 4), TREE(1, 0, 3)));
    CHECK_VEC("[1,1,8,8]", all(TREE(1, NIL, 8), TREE(8, 1)));
    CHECK_VEC("[5]", all(NULL, TREE(5)));
    CHECK_VEC("[]", all(NULL, NULL));
}
