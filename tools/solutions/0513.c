//// h
/* Returns the first value on the lowest level of the tree. */
int find_bottom_left_value(const TreeNode *root);
//// v1
int find_bottom_left_value(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue), *node = root;
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        node = queue[head++];
        if (node->right) queue[tail++] = node->right;
        if (node->left) queue[tail++] = node->left;
    }
    free(queue);
    return node->val;
}
//// v2
static void visit(const TreeNode *node, int depth, int *deepest, int *value) {
    if (!node) return;
    if (depth > *deepest) { /* the first node on a new level */
        *deepest = depth;
        *value = node->val;
    }
    visit(node->left, depth + 1, deepest, value);
    visit(node->right, depth + 1, deepest, value);
}

int find_bottom_left_value(const TreeNode *root) {
    int deepest = 0, value = 0;
    visit(root, 1, &deepest, &value);
    return value;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
static int value_and_free(TreeNode *root) {
    int result = find_bottom_left_value(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(1, value_and_free(TREE(2, 1, 3)));
    CHECK_INT(7, value_and_free(TREE(1, 2, 3, 4, NIL, 5, 6, NIL, NIL, 7)));
    CHECK_INT(5, value_and_free(TREE(5)));
    CHECK_INT(3, value_and_free(TREE(1, NIL, 2, NIL, 3)));
}
