//// h
/* Returns the values of every level, alternately from left to right and from right to left. The caller frees them. */
Vec2 zigzag_level_order(const TreeNode *root);
//// v1
static void collect(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    collect(node->left, depth + 1, levels);
    collect(node->right, depth + 1, levels);
}

Vec2 zigzag_level_order(const TreeNode *root) {
    Vec2 levels = {0};
    collect(root, 0, &levels);
    for (int depth = 1; depth < levels.len; depth += 2) {
        Vec *level = &levels.data[depth];
        for (int l = 0, r = level->len - 1; l < r; l++, r--) swap_int(&level->data[l], &level->data[r]);
    }
    return levels;
}
//// v2
Vec2 zigzag_level_order(const TreeNode *root) {
    Vec2 out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool left_to_right = true;
    queue[tail++] = root;
    while (head < tail) {
        int width = tail - head;
        Vec level = {xmalloc((size_t)width * sizeof(int)), width, width};
        for (int i = 0; i < width; i++) {
            const TreeNode *n = queue[head++];
            level.data[left_to_right ? i : width - 1 - i] = n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec2_push(&out, level);
        left_to_right = !left_to_right;
    }
    free(queue);
    return out;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    CHECK_VEC2("[[3],[20,9],[15,7]]", zigzag_level_order(root));
    tree_free(root);
}

TEST(four_levels) {
    TreeNode *root = TREE(1, 2, 3, 4, 5, 6, 7, 8);
    CHECK_VEC2("[[1],[3,2],[4,5,6,7],[8]]", zigzag_level_order(root));
    tree_free(root);
}

TEST(empty) {
    CHECK_VEC2("[]", zigzag_level_order(NULL));
}
