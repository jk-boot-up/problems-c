//// h
/* Returns the last value of every level, from top to bottom. The caller frees it. */
Vec right_side_view(const TreeNode *root);
//// v1
static void dfs(const TreeNode *n, int depth, Vec *out) {
    if (!n) return;
    if (depth == out->len) vec_push(out, n->val); /* the first node we meet on this level */
    dfs(n->right, depth + 1, out);
    dfs(n->left, depth + 1, out);
}

Vec right_side_view(const TreeNode *root) {
    Vec out = {0};
    dfs(root, 0, &out);
    return out;
}
//// v2
Vec right_side_view(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        vec_push(&out, queue[tail - 1]->val); /* the queue holds exactly one level here */
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return out;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
static Vec view_and_free(TreeNode *root) {
    Vec view = right_side_view(root);
    tree_free(root);
    return view;
}

TEST(example1) {
    CHECK_VEC("[1,3,4]", view_and_free(TREE(1, 2, 3, NIL, 5, NIL, 4)));
}

TEST(left_deeper) {
    CHECK_VEC("[1,3,4,5]", view_and_free(TREE(1, 2, 3, 4, NIL, NIL, NIL, 5)));
}

TEST(empty) {
    CHECK_VEC("[]", right_side_view(NULL));
}
