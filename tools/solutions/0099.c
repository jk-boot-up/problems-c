//// h
/* Two values of a search tree were swapped. Puts them back without changing the shape of the tree. */
void recover_tree(TreeNode *root);
//// v1
static void collect(TreeNode *node, TreeNode **nodes, int *values, int *size) {
    if (!node) return;
    collect(node->left, nodes, values, size);
    nodes[*size] = node;
    values[(*size)++] = node->val;
    collect(node->right, nodes, values, size);
}

void recover_tree(TreeNode *root) {
    size_t n = (size_t)tree_size(root);
    TreeNode **nodes = xmalloc(n * sizeof *nodes);
    int *values = xmalloc(n * sizeof *values), size = 0;
    collect(root, nodes, values, &size);
    sort_ints(values, size);
    for (int i = 0; i < size; i++) nodes[i]->val = values[i];
    free(nodes);
    free(values);
}
//// v2
void recover_tree(TreeNode *root) {
    TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    TreeNode *first = NULL, *second = NULL, *before = NULL, *cur = root;
    int size = 0;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        if (before && cur->val < before->val) {
            if (!first) first = before;
            second = cur;
        }
        before = cur;
        cur = cur->right;
    }
    swap_int(&first->val, &second->val);
    free(stack);
}
//// test
TEST(examples) {
    TreeNode *a = TREE(1, 3, NIL, NIL, 2), *b = TREE(3, 1, 4, NIL, NIL, 2);
    recover_tree(a);
    CHECK_TREE("[3,1,null,null,2]", a);
    recover_tree(b);
    CHECK_TREE("[2,1,4,null,null,3]", b);
}
