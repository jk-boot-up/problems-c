//// h
/* Returns the largest value of each level, from top to bottom. */
Vec largest_values(const TreeNode *root);
//// v1
Vec largest_values(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        int best = INT_MIN;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            best = imax(best, n->val);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec_push(&out, best);
    }
    free(queue);
    return out;
}
//// v2
static void visit(const TreeNode *node, int depth, Vec *largest) {
    if (!node) return;
    if (depth == largest->len) vec_push(largest, node->val);
    else largest->data[depth] = imax(largest->data[depth], node->val);
    visit(node->left, depth + 1, largest);
    visit(node->right, depth + 1, largest);
}

Vec largest_values(const TreeNode *root) {
    Vec largest = {0};
    visit(root, 0, &largest);
    return largest;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
static Vec values_and_free(TreeNode *root) {
    Vec result = largest_values(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_VEC("[1,3,9]", values_and_free(TREE(1, 3, 2, 5, 3, NIL, 9)));
    CHECK_VEC("[1,3]", values_and_free(TREE(1, 2, 3)));
    CHECK_VEC("[]", values_and_free(NULL));
    CHECK_VEC("[-2147483648]", values_and_free(tree_node(INT_MIN, NULL, NULL)));
}
