//// h
/* Returns the values of every level, from left to right. The caller frees them. */
Vec2 level_order(const TreeNode *root);
//// v1
static void collect(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    collect(node->left, depth + 1, levels);
    collect(node->right, depth + 1, levels);
}

Vec2 level_order(const TreeNode *root) {
    Vec2 levels = {0};
    collect(root, 0, &levels);
    return levels;
}
//// v2
Vec2 level_order(const TreeNode *root) {
    Vec2 out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        Vec level = {0};
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            vec_push(&level, n->val);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec2_push(&out, level);
    }
    free(queue);
    return out;
}
//// sub
**O(w)** — the widest level (plus the output). => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    CHECK_VEC2("[[3],[9,20],[15,7]]", level_order(root));
    tree_free(root);
}

TEST(empty) {
    CHECK_VEC2("[]", level_order(NULL));
}
