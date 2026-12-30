//// h
/* Returns whether all levels of the tree are full, except the last one, which is filled from the left. */
bool is_complete_tree(const TreeNode *root);
//// v1
static bool fits(const TreeNode *t, int place, int size) {
    return !t || (place <= size && fits(t->left, 2 * place, size) && fits(t->right, 2 * place + 1, size));
}

bool is_complete_tree(const TreeNode *root) { return fits(root, 1, tree_size(root)); }
//// v2
bool is_complete_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((2 * (size_t)tree_size(root) + 1) * sizeof *queue); /* also holds missing children */
    int head = 0, tail = 0;
    queue[tail++] = root;
    for (; queue[head]; head++) {
        queue[tail++] = queue[head]->left;
        queue[tail++] = queue[head]->right;
    }
    while (head < tail && !queue[head]) head++;
    free(queue);
    return head == tail;
}
//// sub
**Breadth-first with nulls.** => **Breadth-first with null pointers.**
//// test
static void check(bool expected, TreeNode *root) {
    CHECK(is_complete_tree(root) == expected);
    tree_free(root);
}

TEST(examples) {
    check(true, TREE(1, 2, 3, 4, 5, 6));
    check(false, TREE(1, 2, 3, 4, 5, NIL, 7));
    check(true, TREE(1));
    check(false, TREE(1, NIL, 2));
    check(false, TREE(1, 2, 3, NIL, NIL, 4, 5));
}
